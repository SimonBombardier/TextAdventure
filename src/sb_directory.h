#ifndef SB_DIRECTORY_H
#define SB_DIRECTORY_H

    #include <string.h>
    #include <stdlib.h>
    #ifdef _WIN32
        #include <windows.h>
        #define MAX_SB_DIR_NAME MAX_PATH
    #else
        #include <dirent.h>
        #define MAX_SB_DIR_NAME 260
    #endif

    typedef struct SB_DIR{
        char name[MAX_SB_DIR_NAME];
        char path[MAX_SB_DIR_NAME];
        #ifdef _WIN32
            HANDLE handle;
            WIN32_FIND_DATA *p_data;
        #else
            DIR *dr;
            struct dirent *de;
        #endif
    } SB_DIR;

    SB_DIR *sb_dir_open(const char path[]);
    int sb_dir_next(SB_DIR *SB_DIR);
    void sb_dir_close(SB_DIR *SB_DIR);
    void convertSlashesToBackslashes(char str[]);

    #ifdef _WIN32
    int isDataValideDir(WIN32_FIND_DATA *data);
    #else
    int isDataValideDir(struct dirent *data);
    #endif

#endif