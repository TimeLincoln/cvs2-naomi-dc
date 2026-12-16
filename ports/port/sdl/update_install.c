/*
 * update_install.c  A newer release installed over this one, when the player asks: its package for this system
 * (cvs2-windows-X.zip, or cvs2-linux-X.tar.gz for the AppImage) downloaded from the release, and its signature
 * (X.zip.sig, made with the maintainer's key, which GitHub never has) checked against the key built in. Only then
 * are its files written, each beside the one it replaces, and swapped in; the game then starts again as the new one.
 * Without a key in the build, a signature, the AppImage or a folder it can write to, the releases page opens instead
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sdl_front.h"

#include "naomi_host.h"
#include "update_check.h"

#ifdef CVS2_NETPLAY
#include "monocypher.h"
#endif
#include "miniz.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/vfs.h>
#include <unistd.h>
#endif

#define MOST_PACKAGE (64 * 1024 * 1024)
#define MOST_FILES 64
#define OLD_LIST "update_old.txt"   /* Windows: the files swapped out, taken away at the next start */

static volatile int status = UPDATE_IDLE, percent, stop;
static char why[160];
static char got[16];        /* the version being installed */

/* ---- the files of a package ---- */

typedef struct {
    char name[96];          /* as it goes beside the game: cvs2.exe, licenses/GekkoNet.txt */
    unsigned char* data;
    size_t size;
    int run;                /* it's a program: written so it can run */
} PART;

static PART parts[MOST_FILES];
static int nparts;

static void parts_free(void) {
    int i;
    for (i = 0; i < nparts; i++) {
        free(parts[i].data);
    }
    nparts = 0;
}

/* a name inside the package's folder that may be written: letters, digits, ". _ -" and spaces, at the top or in
   licenses/, never the data's folders */
static int name_ok(const char* s) {
    size_t i, n = strlen(s);
    if (n == 0 || n >= sizeof parts[0].name || s[0] == '.' || s[0] == ' ') {
        return 0;
    }
    for (i = 0; i < n; i++) {
        char c = s[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' || c == '_' ||
              c == '-' || c == ' ' || c == '/')) {
            return 0;
        }
    }
    if (strstr(s, "..") != NULL || s[n - 1] == '.' || s[n - 1] == ' ' || strstr(s, "./") != NULL ||
        strstr(s, " /") != NULL) {
        return 0;   /* Windows drops a name's last dots and spaces: cvs2.exe. would be cvs2.exe */
    }
    return strchr(s, '/') == NULL || (strncmp(s, "licenses/", 9) == 0 && strchr(s + 9, '/') == NULL);
}

static int same_name(const char* a, const char* b) {
#ifdef _WIN32
    return _stricmp(a, b) == 0;     /* one file to Windows */
#else
    return strcmp(a, b) == 0;
#endif
}

/* the player's own: the data's folders, the settings, saves, logs and the updater's own files, never replaced */
static int player_file(const char* s) {
    static const char* const mine[] = { "disc", "roms", "licenses", "cvs2.cfg", "eeprom.bin", "backup.bin",
                                        "update_check.txt", OLD_LIST };
    size_t i, n = strlen(s);
    if (strncmp(s, "disc/", 5) == 0 || strncmp(s, "roms/", 5) == 0) {
        return 1;
    }
    for (i = 0; i < sizeof mine / sizeof mine[0]; i++) {
        if (same_name(s, mine[i])) {
            return 1;
        }
    }
    return (n > 4 && (same_name(s + n - 4, ".log") || same_name(s + n - 4, ".old") || same_name(s + n - 4, ".new") ||
                      same_name(s + n - 4, ".dmp")));
}

static int part_add(const char* name, unsigned char* data, size_t size, int run) {
    int i;
    for (i = 0; i < nparts; i++) {
        if (same_name(parts[i].name, name)) {
            free(data);
            return 0;   /* twice in one package */
        }
    }
    if (nparts == MOST_FILES) {
        free(data);
        return 0;
    }
    snprintf(parts[nparts].name, sizeof parts[0].name, "%s", name);
    parts[nparts].data = data, parts[nparts].size = size, parts[nparts].run = run;
    nparts++;
    return 1;
}

static uint32_t le16(const unsigned char* p) {
    return p[0] | (uint32_t)p[1] << 8;
}

static uint32_t le32(const unsigned char* p) {
    return le16(p) | le16(p + 2) << 16;
}

/* the name less the package's own folder (cvs2-windows-0.9.8/), or NULL when it's somewhere else */
static const char* inside(const char* name, const char* top) {
    size_t n = strlen(top);
    return strncmp(name, top, n) == 0 && name[n] == '/' ? name + n + 1 : NULL;
}

#ifdef _WIN32
/* the zip's files: stored or deflated, each one's CRC checked */
static int unzip(const unsigned char* z, size_t n, const char* top) {
    size_t at, i, end = (size_t)-1;
    uint32_t count, dir;
    for (at = n >= 22 ? n - 22 : 0; n >= 22; at--) {     /* its end record, behind a comment of up to 64 KB */
        if (le32(z + at) == 0x06054B50) {
            end = at;
            break;
        }
        if (at == 0 || n - at > 65536 + 22) {
            break;
        }
    }
    if (end == (size_t)-1) {
        snprintf(why, sizeof why, "the package isn't a zip");
        return 0;
    }
    count = le16(z + end + 10);
    dir = le32(z + end + 16);
    for (i = 0, at = dir; i < count; i++) {
        char name[256];
        const char* rest;
        uint32_t method, crc, csize, usize, nlen, xlen, clen, local;
        unsigned char* out;
        size_t data;
        if (at > n || n - at < 46 || le32(z + at) != 0x02014B50) {
            snprintf(why, sizeof why, "the package's list of files is broken");
            return 0;
        }
        method = le16(z + at + 10), crc = le32(z + at + 16), csize = le32(z + at + 20), usize = le32(z + at + 24);
        nlen = le16(z + at + 28), xlen = le16(z + at + 30), clen = le16(z + at + 32), local = le32(z + at + 42);
        if (nlen >= sizeof name || nlen > n - at - 46) {
            snprintf(why, sizeof why, "a name in the package is too long");
            return 0;
        }
        memcpy(name, z + at + 46, nlen);
        name[nlen] = 0;
        at += 46 + nlen + xlen + clen;
        rest = inside(name, top);
        if (rest == NULL || rest[0] == 0 || name[nlen - 1] == '/' || player_file(rest)) {
            continue;   /* its folder, folders, and the player's own files, left alone */
        }
        if (!name_ok(rest) || usize > MOST_PACKAGE || (method != 0 && method != 8) || local > n || n - local < 30) {
            snprintf(why, sizeof why, "the package has a file it shouldn't (%.60s)", name);
            return 0;
        }
        data = local + 30 + le16(z + local + 26) + le16(z + local + 28);
        if (data > n || n - data < csize || (out = malloc(usize ? usize : 1)) == NULL) {
            snprintf(why, sizeof why, "the package is cut short");
            return 0;
        }
        if (method == 0 ? (csize != usize ? 0 : (memcpy(out, z + data, usize), 1))
                        : tinfl_decompress_mem_to_mem(out, usize, z + data, csize, 0) == usize) {
            if ((uint32_t)mz_crc32(MZ_CRC32_INIT, out, usize) != crc) {
                free(out);
            } else if (part_add(rest, out, usize, strstr(rest, ".exe") != NULL)) {
                continue;
            } else {
                snprintf(why, sizeof why, "the package has too many files, or one twice (%.60s)", rest);
                return 0;
            }
        } else {
            free(out);
        }
        snprintf(why, sizeof why, "a file in the package is broken (%.60s)", rest);
        return 0;
    }
    return 1;
}
#else
/* a tar header's octal number, in its field of n bytes */
static size_t octal(const unsigned char* p, int n) {
    size_t v = 0;
    int i;
    for (i = 0; i < n && p[i] == ' '; i++) {
    }
    for (; i < n && p[i] >= '0' && p[i] <= '7'; i++) {
        if (v > ((size_t)-1 >> 3)) {
            return (size_t)-1;
        }
        v = v << 3 | (size_t)(p[i] - '0');
    }
    return v;
}

/* the gzip's tar's files: regular files only */
static int untar(const unsigned char* g, size_t n, const char* top) {
    size_t at = 10, size, i;
    unsigned char *tar, flags;
    if (n < 18 || g[0] != 0x1F || g[1] != 0x8B || g[2] != 8) {
        snprintf(why, sizeof why, "the package isn't a .tar.gz");
        return 0;
    }
    flags = g[3];
    if (flags & 4) {
        at += 2 + le16(g + at);
    }
    for (i = 0; i < 2; i++) {
        if (flags & (8 << i)) {
            while (at < n && g[at] != 0) {
                at++;
            }
            at++;
        }
    }
    at += flags & 2 ? 2 : 0;
    size = le32(g + n - 4);
    if (at >= n - 8 || size > 2u * MOST_PACKAGE || (tar = malloc(size ? size : 1)) == NULL ||
        tinfl_decompress_mem_to_mem(tar, size, g + at, n - 8 - at, 0) != size) {
        snprintf(why, sizeof why, "the package won't unpack");
        return 0;
    }
    for (at = 0; at + 512 <= size && tar[at] != 0; at += 512 + (octal(tar + at + 124, 12) + 511) / 512 * 512) {
        char name[260], kind = (char)tar[at + 156];
        const char* rest;
        size_t len = octal(tar + at + 124, 12);
        unsigned char* out;
        if (len > size || size - at - 512 < len) {
            snprintf(why, sizeof why, "the package is broken");    /* every entry's size checked, kept or not */
            free(tar);
            return 0;
        }
        snprintf(name, sizeof name, "%.155s%s%.100s", tar[at + 345] ? (char*)tar + at + 345 : "", tar[at + 345] ? "/" : "",
                 (char*)tar + at);
        rest = inside(name, top);
        if (rest == NULL || rest[0] == 0 || (kind != '0' && kind != 0) || player_file(rest)) {
            continue;
        }
        if (!name_ok(rest) || len > MOST_PACKAGE || (out = malloc(len ? len : 1)) == NULL) {
            snprintf(why, sizeof why, "the package has a file it shouldn't (%.60s)", name);
            free(tar);
            return 0;
        }
        memcpy(out, tar + at + 512, len);
        if (!part_add(rest, out, len, (octal(tar + at + 100, 8) & 0100) != 0)) {
            snprintf(why, sizeof why, "the package has too many files, or one twice (%.60s)", rest);
            free(tar);
            return 0;
        }
    }
    free(tar);
    return 1;
}
#endif

/* ---- where it goes ---- */

#ifdef _WIN32
static wchar_t folder[MAX_PATH];    /* the game's, with its last backslash */
static wchar_t program[MAX_PATH];   /* the running one */

static int find_folder(void) {
    DWORD n = GetModuleFileNameW(NULL, program, MAX_PATH);
    wchar_t* slash;
    if (n == 0 || n >= MAX_PATH) {
        return 0;
    }
    wcscpy(folder, program);
    slash = wcsrchr(folder, L'\\');
    if (slash == NULL) {
        return 0;
    }
    slash[1] = 0;
    return 1;
}

/* folder + name (ASCII, as name_ok has it) + tail */
static void path_of(wchar_t* out, const char* name, const wchar_t* tail) {
    size_t i, n = wcslen(folder);
    wcscpy(out, folder);
    for (i = 0; name[i] != 0 && n + i < MAX_PATH - 16; i++) {
        out[n + i] = name[i] == '/' ? L'\\' : (wchar_t)name[i];
    }
    out[n + i] = 0;
    wcscat(out, tail);
}

static int writable(void) {
    wchar_t p[MAX_PATH];
    HANDLE h;
    if (!find_folder() || wcslen(folder) + sizeof parts[0].name + 8 >= MAX_PATH) {
        return 0;   /* room for the longest name and .new or .old after it */
    }
    path_of(p, "update_try.tmp", L"");
    h = CreateFileW(p, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        return 0;
    }
    CloseHandle(h);
    return 1;
}

static int write_new(const PART* p) {
    wchar_t path[MAX_PATH];
    HANDLE h;
    DWORD done = 0;
    if (strncmp(p->name, "licenses/", 9) == 0) {
        path_of(path, "licenses", L"");
        CreateDirectoryW(path, NULL);
    }
    path_of(path, p->name, L".new");
    h = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        return 0;
    }
    if (!WriteFile(h, p->data, (DWORD)p->size, &done, NULL) || done != p->size || !FlushFileBuffers(h)) {
        CloseHandle(h);
        DeleteFileW(path);
        return 0;
    }
    CloseHandle(h);
    return 1;
}

/* each new file swapped in; a running program or a loaded library can be renamed, so the old ones go to .old */
static int swap_in(void) {
    wchar_t now[MAX_PATH], old[MAX_PATH], new_[MAX_PATH];
    int i, j, had[MOST_FILES];
    FILE* list;
    path_of(now, OLD_LIST, L"");
    if ((list = _wfopen(now, L"a")) == NULL) {
        snprintf(why, sizeof why, "%s couldn't be written", OLD_LIST);
        return 0;
    }
    for (i = 0; i < nparts; i++) {      /* listed before any is moved: a crash midway is put right at the next start */
        path_of(now, parts[i].name, L"");
        had[i] = GetFileAttributesW(now) != INVALID_FILE_ATTRIBUTES;
        if (had[i]) {
            fprintf(list, "%s.old\n", parts[i].name);
        }
    }
    if (fclose(list) != 0) {
        snprintf(why, sizeof why, "%s couldn't be written", OLD_LIST);
        return 0;
    }
    for (i = 0; i < nparts; i++) {
        path_of(now, parts[i].name, L"");
        path_of(old, parts[i].name, L".old");
        path_of(new_, parts[i].name, L".new");
        DeleteFileW(old);
        if (had[i] && !MoveFileExW(now, old, MOVEFILE_REPLACE_EXISTING)) {
            break;
        }
        if (!MoveFileExW(new_, now, 0)) {
            if (had[i]) {
                MoveFileExW(old, now, 0);
            }
            break;
        }
    }
    if (i < nparts) {
        snprintf(why, sizeof why, "%.60s couldn't be replaced (error %lu)", parts[i].name, (unsigned long)GetLastError());
        for (j = 0; j < nparts; j++) {      /* back as it was */
            path_of(now, parts[j].name, L"");
            path_of(old, parts[j].name, L".old");
            path_of(new_, parts[j].name, L".new");
            if (j < i) {
                MoveFileExW(now, new_, MOVEFILE_REPLACE_EXISTING);
                if (had[j]) {
                    MoveFileExW(old, now, 0);
                }
            }
            DeleteFileW(new_);
        }
        return 0;
    }
    return 1;
}

/* the old files go; the old game may still be closing, so it waits a little for each, and what stays is listed again */
void update_tidy(void) {
    wchar_t p[MAX_PATH], old[MAX_PATH];
    char line[MOST_FILES][128];
    int n = 0, i, k, left = 0, wait = 0;
    FILE* list;
    if (!find_folder()) {
        return;
    }
    path_of(p, OLD_LIST, L"");
    if ((list = _wfopen(p, L"r")) == NULL) {
        return;
    }
    while (n < MOST_FILES && fgets(line[n], sizeof line[n], list) != NULL) {
        size_t len;
        line[n][strcspn(line[n], "\r\n")] = 0;
        len = strlen(line[n]);
        n += len > 4 && strcmp(line[n] + len - 4, ".old") == 0 && name_ok(line[n]);
    }
    fclose(list);
    for (i = 0; i < n; i++) {
        char base[128];
        path_of(old, line[i], L"");
        snprintf(base, sizeof base, "%.*s", (int)strlen(line[i]) - 4, line[i]);
        path_of(p, base, L"");
        if (GetFileAttributesW(p) == INVALID_FILE_ATTRIBUTES && GetFileAttributesW(old) != INVALID_FILE_ATTRIBUTES) {
            MoveFileExW(old, p, 0);     /* an update stopped between its moves: the old one back */
            continue;
        }
        while (!(k = DeleteFileW(old) || GetLastError() == ERROR_FILE_NOT_FOUND) && wait < 20) {
            Sleep(100);     /* two seconds in all */
            wait++;
        }
        if (!k) {
            memmove(line[left++], line[i], sizeof line[0]);
        }
    }
    path_of(p, OLD_LIST, L"");
    if (left == 0) {
        DeleteFileW(p);
    } else if ((list = _wfopen(p, L"w")) != NULL) {
        for (i = 0; i < left; i++) {
            fprintf(list, "%s\n", line[i]);
        }
        fclose(list);
    }
}

static const char* package_name(const char* v, char* out, size_t size) {
    snprintf(out, size, "cvs2-windows-%s.zip", v);
    return out;
}

static int unpack(const unsigned char* data, size_t n, const char* v) {
    char top[48];
    int i;
    snprintf(top, sizeof top, "cvs2-windows-%s", v);
    if (!unzip(data, n, top)) {
        return 0;
    }
    for (i = 0; i < nparts && strcmp(parts[i].name, "cvs2.exe") != 0; i++) {
    }
    if (i == nparts) {
        snprintf(why, sizeof why, "the package has no cvs2.exe");
        return 0;
    }
    return 1;
}

static int put_in(void) {
    int i;
    for (i = 0; i < nparts; i++) {
        wchar_t p[MAX_PATH];
        DWORD a;
        path_of(p, parts[i].name, L"");
        if ((a = GetFileAttributesW(p)) != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY)) {
            snprintf(why, sizeof why, "%.60s is a folder here", parts[i].name);
            return 0;
        }
    }
    for (i = 0; i < nparts; i++) {
        if (!write_new(&parts[i])) {
            wchar_t p[MAX_PATH];
            snprintf(why, sizeof why, "%.60s couldn't be written (error %lu)", parts[i].name, (unsigned long)GetLastError());
            while (--i >= 0) {
                path_of(p, parts[i].name, L".new");
                DeleteFileW(p);
            }
            return 0;
        }
    }
    return swap_in();
}

void update_relaunch(char** argv) {
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    wchar_t* line;
    (void)argv;
    if (status != UPDATE_READY) {
        return;
    }
    memset(&si, 0, sizeof si);
    si.cb = sizeof si;
    line = _wcsdup(GetCommandLineW());
    if (line != NULL && CreateProcessW(program, line, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
    free(line);
}
#else
static char image[1024];        /* the AppImage that's running, from the AppImage's own $APPIMAGE */
static char folder[1024];       /* its folder, with its slash */

#define FUSE_MAGIC 0x65735546

/* $APPIMAGE, when this program runs from that image's own mount ($APPDIR, a FUSE one): another AppImage's $APPIMAGE,
   handed down to a copy run some other way, doesn't count */
static int find_folder(void) {
    const char* a = getenv("APPIMAGE");
    const char* d = getenv("APPDIR");
    char self[PATH_MAX], dir[PATH_MAX], real[PATH_MAX], *slash;
    struct statfs fs;
    ssize_t k;
    if (a == NULL || a[0] != '/' || d == NULL || realpath(d, dir) == NULL ||
        (k = readlink("/proc/self/exe", self, sizeof self - 1)) <= 0 || statfs(dir, &fs) != 0 ||
        (unsigned long)fs.f_type != FUSE_MAGIC) {
        return 0;
    }
    self[k] = 0;
    if (strncmp(self, dir, strlen(dir)) != 0 || self[strlen(dir)] != '/') {
        return 0;
    }
    if (realpath(a, real) == NULL || strlen(real) >= sizeof image) {
        return 0;   /* the file itself, not a link to it: an update writes over the file */
    }
    snprintf(image, sizeof image, "%s", real);
    snprintf(folder, sizeof folder, "%s", real);
    slash = strrchr(folder, '/');
    slash[1] = 0;
    return 1;
}

static int writable(void) {
    return find_folder() && access(folder, W_OK) == 0 && access(image, W_OK) == 0;
}

#define PLAIN_NAME "CvS2-i686.AppImage"

/* the name packages gave the AppImage up to 0.9.8: CvS2-0.9.8-i686.AppImage */
static int versioned(const char* s) {
    size_t n = strlen(s), i;
    if (n <= 5 + 14 || strncmp(s, "CvS2-", 5) != 0 || strcmp(s + n - 14, "-i686.AppImage") != 0) {
        return 0;
    }
    for (i = 5; i < n - 14; i++) {
        if (!((s[i] >= '0' && s[i] <= '9') || s[i] == '.')) {
            return 0;
        }
    }
    return 1;
}

/* an AppImage still named with a version, which an update made wrong: renamed CvS2-i686.AppImage, with a link at
   the old name so shortcuts to it still work. Where a link can't be made (FAT, exFAT) the name stays */
void update_tidy(void) {
    char plain[sizeof image];
    const char* name;
    struct stat st;
    if (!find_folder()) {
        return;
    }
    name = image + strlen(folder);
    if (!versioned(name) || snprintf(plain, sizeof plain, "%s" PLAIN_NAME, folder) >= (int)sizeof plain ||
        lstat(plain, &st) == 0) {
        return;
    }
    if (rename(image, plain) != 0) {
        return;
    }
    if (symlink(PLAIN_NAME, image) != 0) {
        rename(plain, image);
        host_log("update: %s keeps its name (no link can be made here)", name);
        return;
    }
    host_log("update: %s is now " PLAIN_NAME ", with a link at its old name", name);
    snprintf(image, sizeof image, "%s", plain);
}

static const char* package_name(const char* v, char* out, size_t size) {
    snprintf(out, size, "cvs2-linux-%s.tar.gz", v);
    return out;
}

/* the AppImage goes where the running one is, under its name; the rest only where they are already beside it */
static const char* target(const PART* p, char* out, size_t size) {
    size_t n = strlen(p->name);
    struct stat st;
    if (n > 9 && strcmp(p->name + n - 9, ".AppImage") == 0) {
        snprintf(out, size, "%s", image);
        return out;
    }
    snprintf(out, size, "%.1023s%.95s", folder, p->name);
    return stat(out, &st) == 0 && S_ISREG(st.st_mode) ? out : NULL;
}

static int unpack(const unsigned char* data, size_t n, const char* v) {
    char top[48];
    int i;
    size_t k;
    snprintf(top, sizeof top, "cvs2-linux-%s", v);
    if (!untar(data, n, top)) {
        return 0;
    }
    for (i = 0; i < nparts; i++) {
        k = strlen(parts[i].name);
        if (k > 9 && strcmp(parts[i].name + k - 9, ".AppImage") == 0 && strchr(parts[i].name, '/') == NULL) {
            return 1;
        }
    }
    snprintf(why, sizeof why, "the package has no AppImage");
    return 0;
}

/* a part's file, its .new and its .old */
static int paths(int i, char* to, char* new_, char* old) {
    if (target(&parts[i], to, 1200) == NULL) {
        return 0;
    }
    snprintf(new_, 1210, "%.1199s.new", to);
    snprintf(old, 1210, "%.1199s.old", to);
    return 1;
}

/* written as .new (made afresh: never through a link someone left there), then each swapped in with the old kept as
   .old till all are in; a running file can be moved and removed here, as it stays open */
static int put_in(void) {
    char to[1200], new_[1210], old[1210];
    int i, j, fd, ok, written[MOST_FILES];
    for (i = 0; i < nparts; i++) {
        written[i] = 0;
        if (!paths(i, to, new_, old)) {
            continue;
        }
        unlink(new_);
        if ((fd = open(new_, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600)) < 0) {
            ok = 0;
        } else {
            size_t done = 0;
            ssize_t k = 0;
            while (done < parts[i].size && (k = write(fd, parts[i].data + done, parts[i].size - done)) > 0) {
                done += (size_t)k;
            }
            ok = done == parts[i].size && fchmod(fd, parts[i].run ? 0755 : 0644) == 0 && fsync(fd) == 0;
            ok = close(fd) == 0 && ok;
        }
        if (!ok) {
            snprintf(why, sizeof why, "%.60s couldn't be written", parts[i].name);
            for (j = 0; j <= i; j++) {
                if (paths(j, to, new_, old)) {
                    unlink(new_);
                }
            }
            return 0;
        }
        written[i] = 1;
    }
    for (i = 0; i < nparts; i++) {
        if (!written[i] || !paths(i, to, new_, old)) {
            continue;
        }
        unlink(old);
        if (rename(to, old) != 0 || rename(new_, to) != 0) {
            snprintf(why, sizeof why, "%.60s couldn't be replaced", parts[i].name);
            for (j = 0; j < nparts; j++) {      /* back as it was */
                if (written[j] && paths(j, to, new_, old)) {
                    if (j <= i && access(old, F_OK) == 0) {
                        rename(old, to);
                    }
                    unlink(new_);
                }
            }
            return 0;
        }
    }
    for (i = 0; i < nparts; i++) {
        if (written[i] && paths(i, to, new_, old)) {
            unlink(old);
        }
    }
    return 1;
}

void update_relaunch(char** argv) {
    if (status != UPDATE_READY) {
        return;
    }
    argv[0] = image;
    execv(image, argv);
}
#endif

/* ---- the key, the signature ---- */

#if defined(CVS2_UPDATE_KEY_STR) && defined(CVS2_NETPLAY)
#define SIGNED 1
static int hex(const char* s, unsigned char* out, int n) {
    int i, hi, lo;
    for (i = 0; i < n; i++) {
        hi = s[2 * i], lo = s[2 * i + 1];
        hi = hi >= '0' && hi <= '9' ? hi - '0' : hi >= 'a' && hi <= 'f' ? hi - 'a' + 10 : hi >= 'A' && hi <= 'F' ? hi - 'A' + 10 : -1;
        lo = lo >= '0' && lo <= '9' ? lo - '0' : lo >= 'a' && lo <= 'f' ? lo - 'a' + 10 : lo >= 'A' && lo <= 'F' ? lo - 'A' + 10 : -1;
        if (hi < 0 || lo < 0) {
            return 0;
        }
        out[i] = (unsigned char)(hi << 4 | lo);
    }
    return 1;
}

/* what's signed: "cvs2-update", the package's name and its BLAKE2b-512, each after a newline */
static int signed_by_us(const unsigned char* data, size_t n, const char* name, const char* sig_text) {
    unsigned char key[32], sig[64], hash[64], msg[200];
    size_t len;
    if (strlen(CVS2_UPDATE_KEY_STR) != 64 || !hex(CVS2_UPDATE_KEY_STR, key, 32) || strlen(sig_text) < 128 ||
        !hex(sig_text, sig, 64)) {
        return 0;
    }
    crypto_blake2b(hash, 64, data, n);
    len = (size_t)snprintf((char*)msg, sizeof msg - 64, "cvs2-update\n%s\n", name);
    memcpy(msg + len, hash, 64);
    return crypto_eddsa_check(sig, key, msg, len + 64) == 0;
}
#else
#define SIGNED 0
static int signed_by_us(const unsigned char* data, size_t n, const char* name, const char* sig_text) {
    (void)data, (void)n, (void)name, (void)sig_text;
    return 0;
}
#endif

/* ---- the download, in the background ---- */

/* one of the release's files: from GitHub, or for a test from the folder CVS2_UPDATE_FROM (checked the same) */
static int get_file(const char* file, char** buf, int* n, int most, volatile int* pct) {
    const char* from = getenv("CVS2_UPDATE_FROM");
    char path[1200];
    if (from != NULL) {
        FILE* f;
        long len;
        snprintf(path, sizeof path, "%s/%s", from, file);
        *buf = NULL, *n = 0;
        if ((f = fopen(path, "rb")) == NULL) {
            snprintf(why, sizeof why, "GitHub answered 404 (%s isn't in CVS2_UPDATE_FROM)", file);
            return -1;
        }
        fseek(f, 0, SEEK_END);
        len = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (len < 0 || len > most || (*buf = malloc((size_t)len + 1)) == NULL || fread(*buf, 1, (size_t)len, f) != (size_t)len) {
            fclose(f);
            snprintf(why, sizeof why, "%.60s couldn't be read", file);
            return -1;
        }
        fclose(f);
        (*buf)[len] = 0;
        *n = (int)len;
        if (pct != NULL) {
            *pct = 100;
        }
        return *n;
    }
    snprintf(path, sizeof path, "/" UPDATE_REPO "/releases/download/%s/%s", got, file);
    return update_get("github.com", path, buf, n, most, &stop, pct, why, sizeof why);
}

static int getting(void* unused) {
    char name[64], file[80], *sig = NULL, *pkg = NULL;
    int nsig = 0, npkg = 0;
    (void)unused;
    package_name(got, name, sizeof name);
    snprintf(file, sizeof file, "%s.sig", name);
    host_log("update: getting %s%s", name, getenv("CVS2_UPDATE_FROM") != NULL ? " (from CVS2_UPDATE_FROM)" : "");
    if (get_file(file, &sig, &nsig, 1024, NULL) < 0) {
        if (strstr(why, "404") != NULL) {
            snprintf(why, sizeof why, "it isn't signed yet");
        }
    } else {
        if (get_file(name, &pkg, &npkg, MOST_PACKAGE, &percent) >= 0) {
            if (!signed_by_us((unsigned char*)pkg, (size_t)npkg, name, sig)) {
                snprintf(why, sizeof why, "its signature is wrong");
            } else if (!stop && unpack((unsigned char*)pkg, (size_t)npkg, got) && put_in()) {
                host_log("update: %s installed, %d files; the game restarts as it", got, nparts);
                parts_free();
                free(sig);
                free(pkg);
                SDL_MemoryBarrierRelease();
                status = UPDATE_READY;
                return 0;
            }
        }
    }
    parts_free();
    free(sig);
    free(pkg);
    host_log("update: %s not installed: %s", got, stop ? "stopped" : why);
    SDL_MemoryBarrierRelease();
    status = stop ? UPDATE_IDLE : UPDATE_FAILED;
    return 0;
}

const char* update_cannot(void) {
    static int known;
    static const char* said;
    if (!known) {
        known = 1;
        said = !SIGNED ? "this build has no key to check an update with"
#ifndef _WIN32
               : !find_folder() ? "it isn't running from its AppImage"
#endif
               : !writable() ? "its folder can't be written to"
                             : NULL;
    }
    return said;
}

int update_can_install(void) {
    return update_cannot() == NULL;
}

void update_install(void) {
    const char* v = update_newer();
    SDL_Thread* t;
    if (v == NULL || status == UPDATE_GETTING || status == UPDATE_READY) {
        return;
    }
    if (!update_can_install()) {
        update_open();
        return;
    }
    snprintf(got, sizeof got, "%s", v);
    stop = 0, percent = 0, why[0] = 0;
    status = UPDATE_GETTING;
    if ((t = SDL_CreateThread(getting, "update-get", NULL)) != NULL) {
        SDL_DetachThread(t);
    } else {
        snprintf(why, sizeof why, "no thread for it");
        status = UPDATE_FAILED;
    }
}

int update_status(int* pct, const char** said) {
    int s = status;
    SDL_MemoryBarrierAcquire();
    if (pct != NULL) {
        *pct = percent;
    }
    if (said != NULL) {
        *said = why;
    }
    return s;
}

void update_stop(void) {
    if (status == UPDATE_GETTING) {
        stop = 1;
    } else if (status == UPDATE_FAILED) {
        status = UPDATE_IDLE;
    }
}
