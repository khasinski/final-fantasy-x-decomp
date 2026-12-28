/* tu_122 0x171ce8-0x171ef0: low; unk_171CE8 (config/tu_map.tsv) */
/* Constants of the disc layout for libmscd.c: number of the size table and module size files, and sector and size of
 * the file index tables. There is one set for each of the seven languages, but all sets hold the same values. For
 * each constant libmscd.c has a function that chooses the set by the language and the English setting of the save
 * data. The last function returns the build date string. */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/assert_funcs.h"
#include "ffx/movie_work.h"

/* Single-language releases fold these constants into libmscd. */
#ifndef FFX_MSG_LEGACY
int dvd_cd_sizetbl_file_lang3(void) {
    return 15;
}

int dvd_cd_id_sector_lang3(void) {
    return 279;
}

int dvd_cd_fat_sector_lang3(void) {
    return 280;
}

int dvd_cd_fid_sector_lang3(void) {
    return 344;
}

int dvd_cd_fat_size_lang3(void) {
    return 0x20000;
}

int dvd_cd_id_size_lang3(void) {
    return 48;
}

int dvd_cd_fid_size_lang3(void) {
    return 130;
}

int dvd_cd_fat_data_size_lang3(void) {
    return 2;
}

int dvd_cd_modulesize_file_lang3(void) {
    return 16;
}

int dvd_cd_sizetbl_file_lang4(void) {
    return 15;
}

int dvd_cd_id_sector_lang4(void) {
    return 279;
}

int dvd_cd_fat_sector_lang4(void) {
    return 280;
}

int dvd_cd_fid_sector_lang4(void) {
    return 344;
}

int dvd_cd_fat_size_lang4(void) {
    return 0x20000;
}

int dvd_cd_id_size_lang4(void) {
    return 48;
}

int dvd_cd_fid_size_lang4(void) {
    return 130;
}

int dvd_cd_fat_data_size_lang4(void) {
    return 2;
}

int dvd_cd_modulesize_file_lang4(void) {
    return 16;
}

int dvd_cd_sizetbl_file_lang0(void) {
    return 15;
}

int dvd_cd_id_sector_lang0(void) {
    return 279;
}

int dvd_cd_fat_sector_lang0(void) {
    return 280;
}

int dvd_cd_fid_sector_lang0(void) {
    return 344;
}

int dvd_cd_fat_size_lang0(void) {
    return 0x20000;
}

int dvd_cd_id_size_lang0(void) {
    return 48;
}

int dvd_cd_fid_size_lang0(void) {
    return 130;
}

int dvd_cd_fat_data_size_lang0(void) {
    return 2;
}

int dvd_cd_modulesize_file_lang0(void) {
    return 16;
}

int dvd_cd_sizetbl_file_lang6(void) {
    return 15;
}

int dvd_cd_id_sector_lang6(void) {
    return 279;
}

int dvd_cd_fat_sector_lang6(void) {
    return 280;
}

int dvd_cd_fid_sector_lang6(void) {
    return 344;
}

int dvd_cd_fat_size_lang6(void) {
    return 0x20000;
}

int dvd_cd_id_size_lang6(void) {
    return 48;
}

int dvd_cd_fid_size_lang6(void) {
    return 130;
}

int dvd_cd_fat_data_size_lang6(void) {
    return 2;
}

int dvd_cd_modulesize_file_lang6(void) {
    return 16;
}

int dvd_cd_sizetbl_file_english(void) {
    return 15;
}

int dvd_cd_id_sector_english(void) {
    return 279;
}

int dvd_cd_fat_sector_english(void) {
    return 280;
}

int dvd_cd_fid_sector_english(void) {
    return 344;
}

int dvd_cd_fat_size_english(void) {
    return 0x20000;
}

int dvd_cd_id_size_english(void) {
    return 48;
}

int dvd_cd_fid_size_english(void) {
    return 130;
}

int dvd_cd_fat_data_size_english(void) {
    return 2;
}

int dvd_cd_modulesize_file_english(void) {
    return 16;
}

int dvd_cd_sizetbl_file_lang2(void) {
    return 15;
}

int dvd_cd_id_sector_lang2(void) {
    return 279;
}

int dvd_cd_fat_sector_lang2(void) {
    return 280;
}

int dvd_cd_fid_sector_lang2(void) {
    return 344;
}

int dvd_cd_fat_size_lang2(void) {
    return 0x20000;
}

int dvd_cd_id_size_lang2(void) {
    return 48;
}

int dvd_cd_fid_size_lang2(void) {
    return 130;
}

int dvd_cd_fat_data_size_lang2(void) {
    return 2;
}

int dvd_cd_modulesize_file_lang2(void) {
    return 16;
}

int dvd_cd_sizetbl_file_lang5(void) {
    return 15;
}

int dvd_cd_id_sector_lang5(void) {
    return 279;
}

int dvd_cd_fat_sector_lang5(void) {
    return 280;
}

int dvd_cd_fid_sector_lang5(void) {
    return 344;
}

int dvd_cd_fat_size_lang5(void) {
    return 0x20000;
}

int dvd_cd_id_size_lang5(void) {
    return 48;
}

int dvd_cd_fid_size_lang5(void) {
    return 130;
}

int dvd_cd_fat_data_size_lang5(void) {
    return 2;
}

int dvd_cd_modulesize_file_lang5(void) {
    return 16;
}
#endif

void *sa_build_stamp_get(void) {
    return g_SaBuildStamp;
}
