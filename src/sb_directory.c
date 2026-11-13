#include "sb_directory.h"


SB_DIR *sb_dir_open(const char path[]){
    SB_DIR *dir = malloc(sizeof(SB_DIR));
    if (dir == NULL){
        return NULL;
    }

    strcpy(dir->path, path);
    strcat(dir->path, "*");
    #ifdef _WIN32
        dir->p_data = malloc(sizeof(WIN32_FIND_DATA));
        convertSlashesToBackslashes(dir->path);
        dir->handle = FindFirstFile(dir->path, dir->p_data);
        if(dir->handle == INVALID_HANDLE_VALUE){
            free(dir-> p_data);
            free(dir);
            return NULL;
        }
    #endif
    return dir;
}

#ifdef _WIN32
int isDataValideDir(WIN32_FIND_DATA *data){
    if( data->dwFileAttributes != FILE_ATTRIBUTE_HIDDEN &&
        data->dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY
    ){
        return 1;
    } else {
        return 0;
    }
}
#endif

int sb_dir_next(SB_DIR *dir){
    #ifdef _WIN32
        int valide_file = 0;
        while (!valide_file) {
            if(isDataValideDir(dir->p_data)){
                strcpy(dir->name, dir->p_data->cFileName);
                valide_file = 1;
            }    
            if(!FindNextFile(dir->handle, dir->p_data)){
                if(GetLastError() == ERROR_NO_MORE_FILES){
                    FindClose(dir->handle);
                    dir->handle = INVALID_HANDLE_VALUE;
                    break;
                }
                return 0;
            };
        }
        return 1;
    #endif
}

void sb_dir_close(SB_DIR *dir){
    #ifdef _WIN32
        FindClose(dir->handle);
        free(dir->p_data);
        free(dir);
    #endif
}

void convertSlashesToBackslashes(char str[]){
    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] == '/'){
            str[i] = '\\';
        }
    }
}