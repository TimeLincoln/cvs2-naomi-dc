/*
 * mister_sys.c  What else the MiSTer's ARM is doing, for the log: the devices and processes at the start, a line
 * for each burst of late frames saying what took the time (other threads, interrupts), and a summary at the exit.
 * A thread of low priority on CPU1 reads /proc once a second; the game's thread only marks its late frames.
 * Lines are "topic: key=value ...", values with spaces quoted. No addresses (Bluetooth MACs) are logged.
 */

#define _GNU_SOURCE     /* sched_getaffinity, pthread_setname_np */

#include <dirent.h>
#include <fcntl.h>
#include <pthread.h>
#include <sched.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <unistd.h>

#include "mister_front.h"
#include "naomi_host.h"

#define MAX_TASKS 512
#define MAX_IRQS 64
#define MAX_INPUTS 32
#define TOP 6

typedef struct {
    int pid, tid, fd, cpu, alive;
    char name[20];
    uint64_t run_start, run_prev, run_now;      /* ns on a CPU: at the start, at the last sample, now */
} TASK;

typedef struct {
    char label[8], name[48];
    uint64_t start[2], prev[2], now[2];
} IRQ;

typedef struct {
    uint64_t busy[2], all[2];   /* /proc/stat's jiffies, by CPU */
    uint64_t at;                /* mister_us */
} CPUS;

static TASK tasks[MAX_TASKS];
static int ntasks;
static IRQ irqs[MAX_IRQS];
static int nirqs;
static CPUS cpu_start, cpu_prev, cpu_now;
static int game_tid, my_pid;

static char inputs[MAX_INPUTS][96];     /* the input devices' names, to see one come or go */
static int ninputs;

static pthread_t sampler;
static volatile int sampling;
static pthread_mutex_t late_lock = PTHREAD_MUTEX_INITIALIZER;
static struct {
    unsigned first, last, count, worst_us, missed;
    uint64_t at;                /* the last one's time */
} late;                         /* late frames not yet reported */
static unsigned late_total, blips, blip_lines;

/* ---- reading /proc ---- */

static int read_file(const char* path, char* buf, size_t size) {
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    ssize_t n;
    if (fd < 0) {
        buf[0] = 0;
        return 0;
    }
    n = read(fd, buf, size - 1);
    close(fd);
    buf[n > 0 ? n : 0] = 0;
    return n > 0 ? (int)n : 0;
}

static void trim(char* s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == ' ')) {
        s[--n] = 0;
    }
}

static void read_cpus(CPUS* c) {
    static char buf[4096];
    char* p;
    int i;
    memset(c, 0, sizeof *c);
    c->at = mister_us();
    read_file("/proc/stat", buf, sizeof buf);
    for (i = 0; i < 2; i++) {
        char key[8];
        unsigned long long v[8] = { 0 };
        snprintf(key, sizeof key, "cpu%d ", i);
        p = strstr(buf, key);
        if (p != NULL && sscanf(p + strlen(key), "%llu %llu %llu %llu %llu %llu %llu %llu", &v[0], &v[1], &v[2],
                                &v[3], &v[4], &v[5], &v[6], &v[7]) >= 7) {
            c->all[i] = v[0] + v[1] + v[2] + v[3] + v[4] + v[5] + v[6] + v[7];
            c->busy[i] = c->all[i] - v[3] - v[4];
        }
    }
}

/* /proc/interrupts' counts for CPU0 and CPU1, into now[] (a new row added as it is seen) */
static void read_irqs(void) {
    static char buf[8192];
    char* line = buf;
    read_file("/proc/interrupts", buf, sizeof buf);
    line = strchr(line, '\n');      /* the CPUs' heading */
    while (line != NULL && *++line != 0) {
        char label[8], *colon = strchr(line, ':'), *end = strchr(line, '\n'), *p;
        unsigned long long a = 0, b = 0;
        int i, n;
        if (colon == NULL || (end != NULL && colon > end)) {
            break;
        }
        for (p = line; *p == ' '; p++) {
        }
        n = (int)(colon - p) < (int)sizeof label - 1 ? (int)(colon - p) : (int)sizeof label - 1;
        memcpy(label, p, (size_t)n);
        label[n] = 0;
        if (sscanf(colon + 1, "%llu %llu", &a, &b) < 1 || strcmp(label, "Err") == 0) {
            line = end;
            continue;
        }
        for (i = 0; i < nirqs && strcmp(irqs[i].label, label) != 0; i++) {
        }
        if (i == nirqs && nirqs < MAX_IRQS) {
            /* the name: after the counts and the controller's columns, the last field(s) */
            char* q = colon + 1;
            int k;
            IRQ* r = &irqs[nirqs++];
            memset(r, 0, sizeof *r);
            strcpy(r->label, label);
            for (k = 0; k < 2; k++) {                   /* the two counts */
                while (*q == ' ') q++;
                while (*q != ' ' && *q != '\n' && *q != 0) q++;
            }
            while (*q == ' ') q++;
            if (label[0] >= '0' && label[0] <= '9') {   /* a numbered one: "GIC-0 160 Level  name" */
                for (k = 0; k < 3; k++) {
                    while (*q != ' ' && *q != '\n' && *q != 0) q++;
                    while (*q == ' ') q++;
                }
            }
            n = (int)((end != NULL ? end : q + strlen(q)) - q);
            n = n < (int)sizeof r->name - 1 ? n : (int)sizeof r->name - 1;
            memcpy(r->name, q, (size_t)(n > 0 ? n : 0));
            r->name[n > 0 ? n : 0] = 0;
            trim(r->name);
            r->start[0] = r->prev[0] = a, r->start[1] = r->prev[1] = b;
        }
        if (i < nirqs) {
            irqs[i].now[0] = a, irqs[i].now[1] = b;
        }
        line = end;
    }
}

static uint64_t task_run(TASK* t) {
    char b[96];
    unsigned long long run;
    ssize_t n = t->fd >= 0 ? pread(t->fd, b, sizeof b - 1, 0) : -1;
    if (n <= 0) {
        t->alive = 0;
        return t->run_now;
    }
    b[n] = 0;
    return sscanf(b, "%llu", &run) == 1 ? run : t->run_now;
}

/* every thread on the system, its schedstat kept open; those already known keep theirs */
static void find_tasks(void) {
    DIR *d = opendir("/proc"), *t;
    struct dirent *e, *k;
    int i;
    for (i = 0; i < ntasks; i++) {
        tasks[i].alive = tasks[i].alive ? 2 : 0;   /* 2: still to be seen */
    }
    while (d != NULL && (e = readdir(d)) != NULL) {
        char dir[64];
        int pid = atoi(e->d_name);
        if (pid <= 0) {
            continue;
        }
        snprintf(dir, sizeof dir, "/proc/%d/task", pid);
        for (t = opendir(dir); t != NULL && (k = readdir(t)) != NULL;) {
            char path[96], stat[512];
            int tid = atoi(k->d_name);
            TASK* n;
            if (tid <= 0) {
                continue;
            }
            for (i = 0; i < ntasks && !(tasks[i].tid == tid && tasks[i].alive); i++) {
            }
            if (i < ntasks) {
                tasks[i].alive = 1;
                continue;
            }
            for (i = 0; i < ntasks && tasks[i].alive; i++) {
            }
            if (i == ntasks) {
                if (ntasks == MAX_TASKS) {
                    continue;
                }
                ntasks++;
            }
            n = &tasks[i];
            if (n->fd >= 0 && n->tid != 0) {
                close(n->fd);
            }
            memset(n, 0, sizeof *n);
            n->pid = pid, n->tid = tid, n->alive = 1;
            snprintf(path, sizeof path, "%s/%d/schedstat", dir, tid);
            n->fd = open(path, O_RDONLY | O_CLOEXEC);
            snprintf(path, sizeof path, "%s/%d/stat", dir, tid);
            if (read_file(path, stat, sizeof stat) > 0) {
                char *open_ = strchr(stat, '('), *close_ = strrchr(stat, ')');
                if (open_ != NULL && close_ != NULL && close_ > open_) {
                    int len = (int)(close_ - open_ - 1);
                    len = len < (int)sizeof n->name - 1 ? len : (int)sizeof n->name - 1;
                    memcpy(n->name, open_ + 1, (size_t)len);
                    n->name[len] = 0;
                }
            }
            n->run_start = n->run_prev = n->run_now = task_run(n);
            n->alive = 1;
        }
        if (t != NULL) {
            closedir(t);
        }
    }
    if (d != NULL) {
        closedir(d);
    }
    for (i = 0; i < ntasks; i++) {
        if (tasks[i].alive == 2) {
            tasks[i].alive = 0;     /* gone: its time stays in the totals */
        }
    }
}

/* each thread's CPU (the one it last ran on), read when a report needs it */
static int task_cpu(const TASK* t) {
    char path[64], stat[512], *p;
    int i;
    snprintf(path, sizeof path, "/proc/%d/task/%d/stat", t->pid, t->tid);
    if (read_file(path, stat, sizeof stat) == 0 || (p = strrchr(stat, ')')) == NULL) {
        return -1;
    }
    for (i = 2; i < 39 && p != NULL; i++) {         /* field 39: the CPU */
        p = strchr(p + 1, ' ');
    }
    return p != NULL ? atoi(p + 1) : -1;
}

static void sample(void) {
    int i;
    read_cpus(&cpu_now);
    read_irqs();
    for (i = 0; i < ntasks; i++) {
        if (tasks[i].alive) {
            tasks[i].run_now = task_run(&tasks[i]);
        }
    }
}

/* the sample just taken becomes the one the next window starts from */
static void sample_keep(void) {
    int i;
    cpu_prev = cpu_now;
    for (i = 0; i < nirqs; i++) {
        irqs[i].prev[0] = irqs[i].now[0], irqs[i].prev[1] = irqs[i].now[1];
    }
    for (i = 0; i < ntasks; i++) {
        tasks[i].run_prev = tasks[i].run_now;
    }
}

/* ---- the lines ---- */

static double pct(uint64_t part, uint64_t whole) {
    return whole != 0 ? 100.0 * (double)part / (double)whole : 0.0;
}

/* "name=N ..." of the busiest interrupts on CPU (per second), from the window's start (whole: the run's) */
static void irq_list(char* out, size_t size, int cpu, int whole, double secs) {
    int used[MAX_IRQS] = { 0 }, k, n = 0;
    out[0] = 0;
    for (k = 0; k < 4; k++) {
        int i, best = -1;
        uint64_t most = 0;
        for (i = 0; i < nirqs; i++) {
            uint64_t d = irqs[i].now[cpu] - (whole ? irqs[i].start[cpu] : irqs[i].prev[cpu]);
            if (!used[i] && d > most) {
                most = d, best = i;
            }
        }
        if (best < 0 || secs <= 0) {
            break;
        }
        used[best] = 1;
        n += snprintf(out + n, size - (size_t)n, "%s%s=%.0f", n ? " " : "", irqs[best].name[0] ? irqs[best].name :
                      irqs[best].label, (double)most / secs);
        if ((size_t)n >= size) {
            break;
        }
    }
}

/* "name=P ..." of the threads that ran most (percent of one CPU), the game's own thread left out */
static void top_list(char* out, size_t size, int whole, double secs) {
    int used[MAX_TASKS] = { 0 }, k, n = 0;
    out[0] = 0;
    for (k = 0; k < TOP; k++) {
        int i, best = -1;
        uint64_t most = 0;
        for (i = 0; i < ntasks; i++) {
            uint64_t d = tasks[i].run_now - (whole ? tasks[i].run_start : tasks[i].run_prev);
            if (!used[i] && tasks[i].tid != game_tid && tasks[i].tid != 0 && d > most) {
                most = d, best = i;
            }
        }
        if (best < 0 || secs <= 0 || most < 1000000u) {     /* under 1 ms: not worth a mention */
            break;
        }
        used[best] = 1;
        n += snprintf(out + n, size - (size_t)n, "%s%s%s@%d=%.1f", n ? " " : "", tasks[best].name,
                      tasks[best].pid == my_pid ? "*" : "", task_cpu(&tasks[best]), (double)most / 1e7 / secs);
        if ((size_t)n >= size) {
            break;
        }
    }
}

static TASK* game_task(void) {
    int i;
    for (i = 0; i < ntasks; i++) {
        if (tasks[i].tid == game_tid) {
            return &tasks[i];
        }
    }
    return NULL;
}

static void blip_report(unsigned first, unsigned last, unsigned count, unsigned worst_us, unsigned missed) {
    char irq0[256], irq1[256], top[320];
    double secs = (cpu_now.at - cpu_prev.at) / 1e6;
    uint64_t all0 = cpu_now.all[0] - cpu_prev.all[0], all1 = cpu_now.all[1] - cpu_prev.all[1];
    uint64_t busy0 = cpu_now.busy[0] - cpu_prev.busy[0], busy1 = cpu_now.busy[1] - cpu_prev.busy[1];
    TASK* g = game_task();
    double game = g != NULL && secs > 0 ? (double)(g->run_now - g->run_prev) / 1e7 / secs : 0.0;
    irq_list(irq0, sizeof irq0, 0, 0, secs);
    irq_list(irq1, sizeof irq1, 1, 0, secs);
    top_list(top, sizeof top, 0, secs);
    host_log("blip: frames=%u-%u late=%u worst_ms=%.1f window_ms=%.0f cpu0_busy_pct=%.0f cpu1_busy_pct=%.0f "
             "game_pct=%.0f game_cpu=%d others_cpu0_pct=%.0f%s",
             first, last, count, worst_us / 1000.0, secs * 1000.0, pct(busy0, all0), pct(busy1, all1), game,
             g != NULL ? task_cpu(g) : -1, pct(busy0, all0) - game > 0 ? pct(busy0, all0) - game : 0.0,
             missed ? " (some late frames uncounted)" : "");
    host_log("blip: irq_cpu0_per_s=\"%s\" irq_cpu1_per_s=\"%s\"", irq0, irq1);
    host_log("blip: top_pct=\"%s\" (thread@cpu=percent of one CPU, * the game's own)", top);
}

static const char* bus_name(unsigned bus) {
    switch (bus) {
    case 0x03: return "usb";
    case 0x05: return "bluetooth";
    case 0x06: return "virtual";
    case 0x19: return "host";
    default: return "other";
    }
}

/* the input devices, logged (when) and remembered; with a list from before, only those added or removed */
static void inputs_log(const char* when, int changes) {
    static char buf[16384];
    char names[MAX_INPUTS][96];
    int n = 0, i, j;
    char* b = buf;
    read_file("/proc/bus/input/devices", buf, sizeof buf);
    while (b != NULL && *b != 0 && n < MAX_INPUTS) {
        char* next = strstr(b, "\n\n");
        unsigned bus = 0, vid = 0, pid = 0;
        char name[96] = "", handlers[64] = "", *p;
        if (next != NULL) {
            *next = 0;
        }
        if ((p = strstr(b, "I: Bus=")) != NULL) {
            sscanf(p, "I: Bus=%x Vendor=%x Product=%x", &bus, &vid, &pid);
        }
        if ((p = strstr(b, "N: Name=\"")) != NULL) {
            char* q = strchr(p + 9, '"');
            int len = q != NULL ? (int)(q - p - 9) : 0;
            len = len < (int)sizeof name - 1 ? len : (int)sizeof name - 1;
            memcpy(name, p + 9, (size_t)len);
            name[len] = 0;
        }
        if ((p = strstr(b, "H: Handlers=")) != NULL) {
            sscanf(p + 12, "%63[^\n]", handlers);
            trim(handlers);
        }
        if (name[0] != 0) {
            int seen = 0;
            snprintf(names[n], sizeof names[n], "%s", name);
            for (j = 0; j < ninputs; j++) {
                seen |= strcmp(inputs[j], name) == 0;
            }
            if (!changes || !seen) {
                host_log("devices: input%s name=\"%s\" bus=%s vid=%04x pid=%04x handlers=\"%s\"",
                         changes ? " added" : "", name, bus_name(bus), vid, pid, handlers);
            }
            n++;
        }
        b = next != NULL ? next + 2 : NULL;
    }
    if (changes) {
        for (j = 0; j < ninputs; j++) {
            int still = 0;
            for (i = 0; i < n; i++) {
                still |= strcmp(inputs[j], names[i]) == 0;
            }
            if (!still) {
                host_log("devices: input removed name=\"%s\"", inputs[j]);
            }
        }
    }
    (void)when;
    memcpy(inputs, names, sizeof names);
    ninputs = n;
}

static void usb_log(void) {
    DIR* d = opendir("/sys/bus/usb/devices");
    struct dirent* e;
    while (d != NULL && (e = readdir(d)) != NULL) {
        char path[320], vid[8], pid[8], product[64], cls[8], speed[16], driver[48] = "-", link[256];
        DIR* in;
        struct dirent* k;
        if (e->d_name[0] == '.' || strchr(e->d_name, ':') != NULL) {
            continue;       /* an interface, not a device */
        }
        snprintf(path, sizeof path, "/sys/bus/usb/devices/%s/idVendor", e->d_name);
        if (read_file(path, vid, sizeof vid) == 0) {
            continue;
        }
        snprintf(path, sizeof path, "/sys/bus/usb/devices/%s/idProduct", e->d_name);
        read_file(path, pid, sizeof pid);
        snprintf(path, sizeof path, "/sys/bus/usb/devices/%s/product", e->d_name);
        read_file(path, product, sizeof product);
        snprintf(path, sizeof path, "/sys/bus/usb/devices/%s/bDeviceClass", e->d_name);
        read_file(path, cls, sizeof cls);
        snprintf(path, sizeof path, "/sys/bus/usb/devices/%s/speed", e->d_name);
        read_file(path, speed, sizeof speed);
        trim(vid), trim(pid), trim(product), trim(cls), trim(speed);
        /* the first interface's driver */
        snprintf(path, sizeof path, "/sys/bus/usb/devices/%s", e->d_name);
        for (in = opendir(path); in != NULL && (k = readdir(in)) != NULL;) {
            char lp[640];
            ssize_t n;
            if (strchr(k->d_name, ':') == NULL) {
                continue;
            }
            snprintf(lp, sizeof lp, "%s/%s/driver", path, k->d_name);
            n = readlink(lp, link, sizeof link - 1);
            if (n > 0) {
                char* base;
                link[n] = 0;
                base = strrchr(link, '/');
                snprintf(driver, sizeof driver, "%.47s", base != NULL ? base + 1 : link);
                break;
            }
        }
        if (in != NULL) {
            closedir(in);
        }
        host_log("devices: usb port=%s vid=%s pid=%s product=\"%s\" class=%s speed_mbps=%s driver=%s", e->d_name, vid,
                 pid, product, cls, speed, driver);
    }
    if (d != NULL) {
        closedir(d);
    }
}

static void bluetooth_log(void) {
    DIR* d = opendir("/sys/class/bluetooth");
    struct dirent* e;
    int adapters = 0, links = 0;
    char names[128] = "";
    while (d != NULL && (e = readdir(d)) != NULL) {
        if (strncmp(e->d_name, "hci", 3) != 0) {
            continue;
        }
        if (strchr(e->d_name, ':') != NULL) {
            links++;
        } else {
            size_t n = strlen(names);
            adapters++;
            snprintf(names + n, sizeof names - n, "%s%.15s", n ? " " : "", e->d_name);
        }
    }
    if (d != NULL) {
        closedir(d);
    }
    host_log("devices: bluetooth adapters=%d names=\"%s\" links=%d", adapters, names, links);
}

static void cpus_text(int pid, char* out, size_t size) {
    cpu_set_t set;
    int c, n = 0;
    out[0] = 0;
    if (sched_getaffinity(pid, sizeof set, &set) != 0) {
        snprintf(out, size, "?");
        return;
    }
    for (c = 0; c < 8; c++) {
        if (CPU_ISSET(c, &set)) {
            n += snprintf(out + n, size - (size_t)n, "%s%d", n ? "," : "", c);
        }
    }
}

/* the processes (not the kernel's threads, counted), their CPUs, policy, priority and, at the exit, CPU time */
static void procs_log(int at_exit) {
    DIR* d = opendir("/proc");
    struct dirent* e;
    int kernel = 0;
    long page_kb = sysconf(_SC_PAGESIZE) / 1024;
    while (d != NULL && (e = readdir(d)) != NULL) {
        char path[64], cmd[8], stat[512], name[20] = "?", cpus[32], *p;
        int pid = atoi(e->d_name), policy, i, threads = 0;
        long nice = 0, rss = 0;
        struct sched_param sp;
        unsigned long long ut = 0, st = 0;
        if (pid <= 0) {
            continue;
        }
        snprintf(path, sizeof path, "/proc/%d/cmdline", pid);
        if (read_file(path, cmd, sizeof cmd) == 0) {
            kernel++;
            continue;
        }
        snprintf(path, sizeof path, "/proc/%d/stat", pid);
        if (read_file(path, stat, sizeof stat) == 0 || (p = strrchr(stat, ')')) == NULL) {
            continue;
        }
        {
            char* o = strchr(stat, '(');
            int len = o != NULL ? (int)(p - o - 1) : 0;
            len = len < (int)sizeof name - 1 ? len : (int)sizeof name - 1;
            memcpy(name, o + 1, (size_t)(len > 0 ? len : 0));
            name[len > 0 ? len : 0] = 0;
        }
        /* fields from 3 on: utime 14, stime 15, nice 19, threads 20, rss 24 */
        for (i = 3; i <= 24 && p != NULL; i++) {
            p = strchr(p + 1, ' ');
            if (p == NULL) {
                break;
            }
            if (i == 14) ut = strtoull(p + 1, NULL, 10);
            if (i == 15) st = strtoull(p + 1, NULL, 10);
            if (i == 19) nice = strtol(p + 1, NULL, 10);
            if (i == 20) threads = atoi(p + 1);
            if (i == 24) rss = strtol(p + 1, NULL, 10);
        }
        policy = sched_getscheduler(pid) & ~0x40000000;     /* without SCHED_RESET_ON_FORK */
        sp.sched_priority = 0;
        sched_getparam(pid, &sp);
        cpus_text(pid, cpus, sizeof cpus);
        if (at_exit) {
            host_log("procs: pid=%d name=%s cpus=%s policy=%s prio=%d nice=%ld threads=%d rss_kb=%ld cpu_s=%.1f%s", pid,
                     name, cpus, policy == SCHED_FIFO ? "fifo" : policy == SCHED_RR ? "rr" : "other", sp.sched_priority,
                     nice, threads, rss * page_kb, (ut + st) / (double)sysconf(_SC_CLK_TCK),
                     pid == my_pid ? " (the game)" : "");
        } else {
            host_log("procs: pid=%d name=%s cpus=%s policy=%s prio=%d nice=%ld threads=%d rss_kb=%ld%s", pid, name, cpus,
                     policy == SCHED_FIFO ? "fifo" : policy == SCHED_RR ? "rr" : "other", sp.sched_priority, nice,
                     threads, rss * page_kb, pid == my_pid ? " (the game)" : "");
        }
    }
    if (d != NULL) {
        closedir(d);
    }
    host_log("procs: kernel_threads=%d", kernel);
}

static void irqs_log(void) {
    int i;
    for (i = 0; i < nirqs; i++) {
        char path[80], cpus[32] = "", on[32] = "";
        if (irqs[i].label[0] < '0' || irqs[i].label[0] > '9' || irqs[i].now[0] + irqs[i].now[1] == 0) {
            continue;
        }
        snprintf(path, sizeof path, "/proc/irq/%s/smp_affinity_list", irqs[i].label);
        read_file(path, cpus, sizeof cpus);
        snprintf(path, sizeof path, "/proc/irq/%s/effective_affinity_list", irqs[i].label);
        read_file(path, on, sizeof on);
        trim(cpus), trim(on);
        /* allowed: where it may go; effective: where it goes (the GIC takes one); the counts since the boot */
        host_log("irqs: irq=%s name=\"%s\" cpus_allowed=%s cpus_effective=%s count_cpu0=%llu count_cpu1=%llu",
                 irqs[i].label, irqs[i].name, cpus[0] ? cpus : "?", on[0] ? on : "?",
                 (unsigned long long)irqs[i].now[0], (unsigned long long)irqs[i].now[1]);
    }
}

/* ---- the sampler ---- */

static void* sampler_main(void* arg) {
    unsigned ticks = 0;
    uint64_t last_blip = 0;
    (void)arg;
    mister_on_cpu1();
    setpriority(PRIO_PROCESS, (id_t)syscall(SYS_gettid), 10);
    while (sampling) {
        unsigned first = 0, last_ = 0, count = 0, worst = 0, missed = 0;
        uint64_t now;
        usleep(100000);
        now = mister_us();
        pthread_mutex_lock(&late_lock);
        /* a burst reported 300 ms after its last late frame, and no more than one report each 2 s */
        if (late.count != 0 && now - late.at >= 300000u && now - last_blip >= 2000000u) {
            first = late.first, last_ = late.last, count = late.count, worst = late.worst_us, missed = late.missed;
            memset(&late, 0, sizeof late);
        }
        pthread_mutex_unlock(&late_lock);
        if (count != 0) {
            sample();
            blips++;
            blip_lines++;
            blip_report(first, last_, count, worst, missed);
            sample_keep();
            last_blip = now;
            continue;
        }
        if (++ticks % 10 == 0) {           /* each second: the window a late frame is measured over */
            if (ticks % 100 == 0) {        /* each 10 s: threads started since, and the inputs that came or went */
                find_tasks();
                inputs_log("now", 1);
            }
            sample();
            sample_keep();
        }
    }
    return NULL;
}

/* ---- from the game ---- */

void mister_sys_start(void) {
    pthread_attr_t a;
    my_pid = (int)getpid();
    game_tid = (int)syscall(SYS_gettid);
    inputs_log("start", 0);
    usb_log();
    bluetooth_log();
    procs_log(0);
    read_cpus(&cpu_start);
    find_tasks();
    read_irqs();
    irqs_log();
    sample();
    sample_keep();
    cpu_prev = cpu_now;
    sampling = 1;
    pthread_attr_init(&a);
    pthread_attr_setstacksize(&a, 256 << 10);
    if (pthread_create(&sampler, &a, sampler_main, NULL) == 0) {
        pthread_setname_np(sampler, "cvs2-sys");
    } else {
        sampling = 0;
    }
    pthread_attr_destroy(&a);
}

/* a frame shown late (from the game's thread: a lock tried, never waited for) */
void mister_sys_late(unsigned frame, unsigned us) {
    late_total++;
    if (pthread_mutex_trylock(&late_lock) != 0) {
        late.missed++;      /* read unlocked: only a flag in the report */
        return;
    }
    if (late.count == 0) {
        late.first = frame;
    }
    late.last = frame;
    late.count++;
    late.worst_us = us > late.worst_us ? us : late.worst_us;
    late.at = mister_us();
    pthread_mutex_unlock(&late_lock);
}

void mister_sys_stop(unsigned frames) {
    char irq0[256], irq1[256], top[320];
    double secs;
    if (!sampling) {
        return;
    }
    sampling = 0;
    pthread_join(sampler, NULL);
    find_tasks();
    sample();
    secs = (cpu_now.at - cpu_start.at) / 1e6;
    {
        uint64_t all0 = cpu_now.all[0] - cpu_start.all[0], all1 = cpu_now.all[1] - cpu_start.all[1];
        uint64_t busy0 = cpu_now.busy[0] - cpu_start.busy[0], busy1 = cpu_now.busy[1] - cpu_start.busy[1];
        TASK* g = game_task();
        double game = g != NULL && secs > 0 ? (double)(g->run_now - g->run_start) / 1e7 / secs : 0.0;
        host_log("summary: seconds=%.1f frames=%u late=%u blips=%u cpu0_busy_pct=%.1f cpu1_busy_pct=%.1f game_pct=%.1f "
                 "others_cpu0_pct=%.1f", secs, frames, late_total, blips, pct(busy0, all0), pct(busy1, all1), game,
                 pct(busy0, all0) - game > 0 ? pct(busy0, all0) - game : 0.0);
    }
    irq_list(irq0, sizeof irq0, 0, 1, secs);
    irq_list(irq1, sizeof irq1, 1, 1, secs);
    top_list(top, sizeof top, 1, secs);
    host_log("summary: irq_cpu0_per_s=\"%s\" irq_cpu1_per_s=\"%s\"", irq0, irq1);
    host_log("summary: top_pct=\"%s\" (thread@cpu=percent of one CPU, * the game's own)", top);
    inputs_log("exit", 1);
    procs_log(1);
}
