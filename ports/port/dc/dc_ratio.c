/*
 * dc_ratio.c  The ratio match survival's ranking, kept in a file beside the executable: the memory card's system file has
 * no place for it, and a changed layout would stop the card's saves from other versions being read.
 */

#include <stdio.h>
#include <string.h>

#include "naomi_host.h"

#define MAGIC "CVS2RATIO1"

/* the table as the file has it, when the file is of this size and kind; else as it is */
void host_ratio_rank_load(void* table, int size) {
    char magic[sizeof MAGIC];
    FILE* f = fopen(host_save_path("ratio_ranking.bin"), "rb");
    if (f == NULL) {
        return;
    }
    if (fread(magic, sizeof magic, 1, f) == 1 && memcmp(magic, MAGIC, sizeof magic) == 0) {
        fread(table, 1, (size_t)size, f);
    }
    fclose(f);
}

void host_ratio_rank_save(const void* table, int size) {
    FILE* f = fopen(host_save_path("ratio_ranking.bin"), "wb");
    if (f == NULL) {
        return;
    }
    fwrite(MAGIC, sizeof MAGIC, 1, f);
    fwrite(table, 1, (size_t)size, f);
    fclose(f);
}

/* The eight EX grooves (src/dc/groove_edit.c): the card has a place for two. */
#define EX_MAGIC "CVS2EXGR1"

void host_ex_bank_load(void* bank, int size) {
    char magic[sizeof EX_MAGIC];
    unsigned char read[512];
    if (host_netplay) {
        return;
    }
    FILE* f = fopen(host_save_path("ex_grooves.bin"), "rb");
    if (f == NULL) {
        return;
    }
    if (size <= (int)sizeof read && fread(magic, sizeof magic, 1, f) == 1 && memcmp(magic, EX_MAGIC, sizeof magic) == 0
        && fread(read, 1, (size_t)size, f) == (size_t)size) {
        memcpy(bank, read, (size_t)size);   /* a whole file only */
    }
    fclose(f);
}

void host_ex_bank_save(const void* bank, int size) {
    char path[1100], tmp[1110];
    FILE* f;
    int whole;
    if (host_netplay) {
        return;
    }
    snprintf(path, sizeof path, "%s", host_save_path("ex_grooves.bin"));
    snprintf(tmp, sizeof tmp, "%s.new", path);
    if ((f = fopen(tmp, "wb")) == NULL) {
        return;
    }
    whole = fwrite(EX_MAGIC, sizeof EX_MAGIC, 1, f) == 1 && fwrite(bank, 1, (size_t)size, f) == (size_t)size;
    if (fclose(f) != 0 || !whole) {
        remove(tmp);
        return;
    }
    remove(path);
    rename(tmp, path);
}
