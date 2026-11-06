#include "directory.h"

DIR dir_open(const char path[]){
    DIR dir;
    strcpy(dir.path, path);
    #ifdef _WIN32
        FindFirstFile(path, dir.p_file_data);
    #endif
}

DIR dir_next(DIR dir){
    #ifdef _WIN32
        int valide_file = 0;
        while (!valide_file) {
            if(dir.p_file_data->dwFileAttributes != FILE_ATTRIBUTE_HIDDEN && dir.p_file_data->dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY){
                strcpy(dir.name, dir.p_file_data->cFileName);
                valide_file = 1;
            }    
            FindNextFile(dir.p_file_data, dir.p_file_data);
        }
        return dir;
    #endif
}

void dir_close(DIR dir){
    #ifdef _WIN32
        FindClose(dir.p_file_data);
    #endif
}