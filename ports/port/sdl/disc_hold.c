/*
 * disc_hold.c  The Dreamcast disc kept in memory on the PC, Linux and the MiSTer, as the arcade's ROM is, so that a
 * load never waits for the card. Once the game has started, a thread of its own reads each file the game can read:
 * a folder's files (and on the MiSTer an image's tracks) twice, so that the system keeps them in its file cache, which
 * it gives back should anything need the memory more; a CHD's hunks are kept unpacked here instead (chd_read wrapped,
 * the MiSTer), and let go of, the music's first, when free memory runs low. The game's reads themselves are as they
 * were, and complete in the same frames. CVS2_DC_HOLD=0: nothing read ahead.
 */

#ifndef _WIN32
#define _GNU_SOURCE
#endif

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#include <pthread.h>
#include <strings.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif

#include "naomi_host.h"
#include "disc_hold.h"

#define STEP (256u << 10)           /* bytes a read: a stop waits for one at most */
#define HD_FIRST 45000              /* track 3's first sector, where its ISO 9660 file system counts from */

typedef struct {
    char name[32];
    uint32_t size;
} FILE_ENTRY;

static FILE_ENTRY* list;
static int n_list, max_list;
static char dir[1024];
static volatile int stop;
static int running;
static int filled;                  /* dir's files all read once: a restart's start reads them no more (a restart
                                       part way through reads them again, from the hunks kept so far) */
#ifdef _WIN32
static HANDLE thread;
#define same_name _stricmp
#else
static pthread_t thread;
#define same_name strcasecmp
#endif

/* the disc's own files alone, by their ISO 9660 names (8.3, capitals): not a folder's image, its tracks, a .part
   or the handhelds' pack; and not the DreamPassport's, which the game never reads */
static int unread(const char* name) {
    const char* dot = strchr(name, '.');
    const char* c;
    if (dot == NULL || dot == name || dot - name > 8 || strlen(dot + 1) > 3 || strchr(dot + 1, '.') != NULL) {
        return 1;
    }
    for (c = name; *c != 0; c++) {
        if (*c != '.' && *c != '_' && !isdigit((unsigned char)*c) && !(*c >= 'A' && *c <= 'Z')) {
            return 1;
        }
    }
    return same_name(name, "2_DP.BIN") == 0 || same_name(name, "DP3.INI") == 0 || strncmp(name, "CVS2DISC.", 9) == 0;
}

static void add(const char* name, long size) {
    if (strlen(name) >= sizeof list[0].name || unread(name) || size <= 0) {
        return;
    }
    if (n_list == max_list) {
        FILE_ENTRY* more = realloc(list, (size_t)(max_list + 256) * sizeof *list);
        if (more == NULL) {
            return;
        }
        list = more;
        max_list += 256;
    }
    strcpy(list[n_list].name, name);
    list[n_list++].size = (uint32_t)size;
}

static void list_folder(void) {
#ifdef _WIN32
    char pattern[1100];
    WIN32_FIND_DATAA e;
    HANDLE h;
    snprintf(pattern, sizeof pattern, "%s/*", dir);
    if ((h = FindFirstFileA(pattern, &e)) == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        if (!(e.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && e.nFileSizeHigh == 0) {
            add(e.cFileName, (long)e.nFileSizeLow);
        }
    } while (FindNextFileA(h, &e));
    FindClose(h);
#else
    char path[1400];
    struct dirent* e;
    struct stat st;
    DIR* d = opendir(dir);
    if (d == NULL) {
        return;
    }
    while ((e = readdir(d)) != NULL) {
        snprintf(path, sizeof path, "%s/%s", dir, e->d_name);
        if (stat(path, &st) == 0 && S_ISREG(st.st_mode)) {
            add(e->d_name, (long)st.st_size);
        }
    }
    closedir(d);
#endif
}

#ifdef CVS2_MISTER
static uint32_t le32(const uint8_t* p) {
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

/* the files in the image's top folder, from its ISO 9660 directory */
static void list_image(void) {
    uint8_t vol[2048], *root;
    uint32_t lba, bytes, at = 0;
    if (dc_image_read(HD_FIRST + 16, sizeof vol, 0, vol, sizeof vol) != sizeof vol) {
        return;
    }
    lba = le32(vol + 158);
    bytes = le32(vol + 166);
    if (bytes > (1u << 20) || (root = malloc(bytes)) == NULL) {
        return;
    }
    if (dc_image_read(lba, bytes, 0, root, bytes) != bytes) {
        bytes = 0;
    }
    while (at + 34 <= bytes) {
        const uint8_t* r = root + at;
        char name[32];
        unsigned n = r[32], k;
        if (r[0] == 0) {
            at = (at / 2048 + 1) * 2048;    /* no record crosses a sector */
            continue;
        }
        if (!(r[25] & 2) && n > 1 && n < sizeof name && at + 33 + n <= bytes) {
            for (k = 0; k < n && r[33 + k] != ';'; k++) {
                name[k] = (char)r[33 + k];
            }
            name[k] = 0;
            add(name, (long)le32(r + 10));
        }
        at += r[0];
    }
    free(root);
}

/* the MiSTer's free memory now (MemAvailable), in bytes */
static uint64_t mem_free(void) {
    char line[128];
    unsigned long kb = 0;
    FILE* f = fopen("/proc/meminfo", "r");
    while (f != NULL && fgets(line, sizeof line, f) != NULL) {
        if (sscanf(line, "MemAvailable: %lu kB", &kb) == 1) {
            break;
        }
    }
    if (f != NULL) {
        fclose(f);
    }
    return (uint64_t)kb << 10;
}

/* ---- a CHD's hunks kept unpacked: the game's reads of one (dc_image.c) take it from here ---- */

#include "../ext/libchdr/include/libchdr/chd.h"

#define CHD_RESERVE (192u << 20)    /* free memory the hunks are kept within, at the start */
#define CHD_LOW (128u << 20)        /* hunks let go of while free memory is below this */

chd_error __real_chd_read(chd_file* chd, uint32_t hunk, void* buffer);

static pthread_mutex_t hunk_lock = PTHREAD_MUTEX_INITIALIZER;
static uint8_t** hunks;             /* by number, or NULL */
static uint32_t* kept_order;        /* in the order kept: let go of from the last */
static uint32_t n_hunks, hunk_bytes, n_kept, n_skipped;
static uint8_t held_sha1[CHD_SHA1_BYTES];   /* the CHD they are of: another's reads (the arcade's) pass by */
static uint64_t hunk_most;
static __thread int filling;        /* this thread's reads keep their hunks */

chd_error __wrap_chd_read(chd_file* chd, uint32_t hunk, void* buffer) {
    const chd_header* h = chd_get_header(chd);
    chd_error err;
    uint8_t* copy;
    pthread_mutex_lock(&hunk_lock);
    if (hunks != NULL && hunk < n_hunks && hunks[hunk] != NULL && memcmp(h->sha1, held_sha1, sizeof held_sha1) == 0) {
        memcpy(buffer, hunks[hunk], hunk_bytes);
        pthread_mutex_unlock(&hunk_lock);
        return CHDERR_NONE;
    }
    pthread_mutex_unlock(&hunk_lock);
    err = __real_chd_read(chd, hunk, buffer);
    if (err != CHDERR_NONE || !filling) {
        return err;
    }
    pthread_mutex_lock(&hunk_lock);
    if (hunks == NULL) {
        n_hunks = h->totalhunks;
        hunk_bytes = h->hunkbytes;
        memcpy(held_sha1, h->sha1, sizeof held_sha1);
        hunks = calloc(n_hunks, sizeof *hunks);
        kept_order = malloc((size_t)n_hunks * sizeof *kept_order);
        if (hunks == NULL || kept_order == NULL) {
            free(hunks);
            free(kept_order);
            hunks = NULL;
            kept_order = NULL;
            n_hunks = 0;
        }
    }
    if (hunk < n_hunks && hunks[hunk] == NULL && memcmp(h->sha1, held_sha1, sizeof held_sha1) == 0) {
        if ((uint64_t)(n_kept + 1) * hunk_bytes <= hunk_most && (copy = malloc(hunk_bytes)) != NULL) {
            memcpy(copy, buffer, hunk_bytes);
            hunks[hunk] = copy;
            kept_order[n_kept++] = hunk;
        } else {
            n_skipped++;
        }
    }
    pthread_mutex_unlock(&hunk_lock);
    return err;
}

/* the hunks kept last let go of until free memory is above CHD_LOW again; the MB let go of */
static unsigned give_back(void) {
    uint64_t was = (uint64_t)n_kept * hunk_bytes;
    while (n_kept > 0 && mem_free() < CHD_LOW + (16u << 20)) {
        int k;
        pthread_mutex_lock(&hunk_lock);
        for (k = 0; k < 256 && n_kept > 0; k++) {
            uint32_t h = kept_order[--n_kept];
            free(hunks[h]);
            hunks[h] = NULL;
        }
        pthread_mutex_unlock(&hunk_lock);
    }
    return (unsigned)((was - (uint64_t)n_kept * hunk_bytes) >> 20);
}

static void hunks_free(void) {
    uint32_t i;
    pthread_mutex_lock(&hunk_lock);
    for (i = 0; i < n_kept; i++) {
        free(hunks[kept_order[i]]);
    }
    free(hunks);
    free(kept_order);
    hunks = NULL;
    kept_order = NULL;
    n_hunks = n_kept = n_skipped = 0;
    pthread_mutex_unlock(&hunk_lock);
}
#endif

static double now_s(void) {
#ifdef _WIN32
    return GetTickCount64() / 1e3;
#else
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + t.tv_nsec / 1e9;
#endif
}

static int is_music(const char* name) {
    return strncmp(name, "ADX_", 4) == 0;
}

/* a file read through, as the game reads it; 1 when whole */
static int read_through(const FILE_ENTRY* e, uint8_t* buf) {
    char path[1100];
    long size = 0;
    uint32_t at = 0;
    DC_FILE* f;
    snprintf(path, sizeof path, "%s/%s", dir, e->name);
    if ((f = dc_file_open(path, &size)) == NULL) {
        return 0;
    }
    while (at < (uint32_t)size && !stop) {
        uint32_t n = (uint32_t)size - at < STEP ? (uint32_t)size - at : STEP;
        if (dc_file_read(f, (long)at, buf, n) != n) {
            break;
        }
        at += n;
    }
    dc_file_close(f);
    return at == (uint32_t)size;
}

/* the game's own files first, then the music; a folder's (or a track's) twice, the second time from the file cache,
   so that it keeps them among the pages in use and lets go of others first */
static void fill(void) {
    uint8_t* buf = filled ? NULL : malloc(STEP);
    double t0 = now_s();
    int pass, i, n = 0, chd = 0;
    uint64_t bytes = 0;
#ifdef CVS2_MISTER
    chd = dc_image_chd();
    if (n_kept == 0) {
        hunk_most = mem_free() > CHD_RESERVE ? mem_free() - CHD_RESERVE : 0;
    }
    filling = 1;
#endif
    for (pass = 0; pass < (chd ? 2 : 3) && buf != NULL; pass++) {
        for (i = 0; i < n_list && !stop; i++) {
            if (pass < 2 && is_music(list[i].name) != pass) {
                continue;
            }
            if (read_through(&list[i], buf) && pass < 2) {
                n++;
                bytes += list[i].size;
            }
        }
    }
    free(buf);
    if (stop) {
        return;
    }
#ifdef CVS2_MISTER
    filling = 0;
    if (chd) {
        if (!filled) {
            host_log("disc: %d files, %.1f MB, read in %.1f s: the CHD's %u hunks they need kept unpacked, %.1f MB%s",
                     n, bytes / 1048576.0, now_s() - t0, n_kept, (double)n_kept * hunk_bytes / 1048576.0,
                     n_skipped ? " (the rest didn't fit)" : "");
        }
        filled = 1;
        /* then free memory watched: the hunks kept give way to the game */
        while (!stop && n_kept > 0) {
            unsigned mb;
            usleep(500000);
            if (mem_free() < CHD_LOW && (mb = give_back()) != 0) {
                host_log("disc: free memory below %u MB: %u MB of the CHD's hunks let go of, %u kept", CHD_LOW >> 20, mb,
                         n_kept);
            }
        }
        return;
    }
#endif
    if (!filled) {
        host_log("disc: %d files, %.1f MB, read into the file cache in %.1f s", n, bytes / 1048576.0, now_s() - t0);
    }
    filled = 1;
}

#ifdef _WIN32
static DWORD WINAPI fill_main(LPVOID arg) {
    (void)arg;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_LOWEST);
    fill();
    return 0;
}
#else
static void* fill_main(void* arg) {
    (void)arg;
#ifdef __linux__
    setpriority(PRIO_PROCESS, (id_t)syscall(SYS_gettid), 19);
#endif
    fill();
    return NULL;
}
#endif

/* the thread stopped, what it keeps kept */
static void halt(void) {
    if (running) {
        stop = 1;
#ifdef _WIN32
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
#else
        pthread_join(thread, NULL);
#endif
        running = 0;
    }
}

void disc_hold_start(const char* disc_path) {
    static int hooked;
    const char* e = getenv("CVS2_DC_HOLD");
    if ((e != NULL && atoi(e) == 0) || running) {
        return;
    }
    if (!hooked) {
        /* stopped before a restart puts the disc's reader back as it started, and before the program ends */
        host_stop_hook = halt;
        atexit(halt);
        hooked = 1;
    }
    if (strcmp(dir, disc_path) != 0) {
        disc_hold_drop();
        snprintf(dir, sizeof dir, "%s", disc_path);
    }
    if (n_list == 0) {
        if (dc_image_mounted()) {
#ifdef CVS2_MISTER
            list_image();
#else
            return;     /* read by the game's thread alone (dc_image.c takes no lock here) */
#endif
        } else {
            list_folder();
        }
    }
#ifndef CVS2_MISTER
    if (filled) {
        return;         /* the file cache keeps them */
    }
#endif
    stop = 0;
#ifdef _WIN32
    running = (thread = CreateThread(NULL, 0, fill_main, NULL, 0, NULL)) != NULL;
#else
    running = pthread_create(&thread, NULL, fill_main, NULL) == 0;
#endif
    if (!running) {
        host_log("disc: not read ahead (no thread for it)");
    }
}

/* the arcade's start, or another disc's */
void disc_hold_drop(void) {
    halt();
#ifdef CVS2_MISTER
    hunks_free();
#endif
    free(list);
    list = NULL;
    n_list = max_list = 0;
    filled = 0;
    dir[0] = 0;
}
