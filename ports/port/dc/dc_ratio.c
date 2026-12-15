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
