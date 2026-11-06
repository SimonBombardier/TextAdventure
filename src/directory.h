#ifndef DIRECTORY_H
#define DIRECTORY_H

    #include <string.h>
    #ifdef _WIN32
        #include <windows.h>
        #define MAX_DIR_NAME MAX_PATH
    #else
        #include <dirent.h>
        #define MAX_DIR_NAME 260
    #endif

    typedef struct DIR{
        char name[MAX_DIR_NAME];
        char path[MAX_DIR_NAME];
        #ifdef _WIN32
            WIN32_FIND_DATA *p_file_data;
        #endif
    } DIR;

    DIR dir_open(const char path[]);
    DIR dir_next(DIR dir);
    void dir_close(DIR dir);

#endif