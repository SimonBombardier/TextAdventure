#include <stdio.h>
#ifdef _WIN32
        #include <windows.h>
#endif

#define MAX_COL_SIZE 8

void sbcui_init(){
    #ifdef _WIN32
    // Set console to UTF-8 output    
    SetConsoleOutputCP(CP_UTF8);
        // Enable ANSI escape sequences.
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        GetConsoleMode(handle, &mode);
        SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING | ENABLE_PROCESSED_OUTPUT);
    #endif

    // TODO : Validate state of console
    //printf("\e[6n");
}

int sbcui_clearscreen(){
    return printf("\e[2J");
}

int sbcui_print(const char* string){
    int i = 0;
    int toSkip = 0;
    while (string[i] != '\0'){
        if(string[i] == '$'){
            
            switch (string[i+1]) {
                // Color
                case 'c':
                    toSkip = 2;    
                    char col[MAX_COL_SIZE] = {};
                    for (int j = 0; j < MAX_COL_SIZE; j++){
                        if(string[i+toSkip] >= '0' && string[i+toSkip] <= '9'){
                            col[j] = string[i+toSkip];
                            toSkip += 1;
                        }
                    }
                    printf("\e[%sm", col);
                    break;
                // Reset
                case 'r':
                    printf("\e[0m");
                    toSkip = 1;
                    break;
                // Bold
                case 'b':
                    printf("\e[1m");
                    toSkip = 1;
                    break;
                // Dim
                case 'd':
                    printf("\e[2m");
                    toSkip = 1;
                    break;
                // Italic
                case 'i':
                    printf("\e[3m");
                    toSkip = 1;
                    break;
                // Underline
                case 'u':
                    printf("\e[4m");
                    toSkip = 1;
                    break;
                // Crossed-out
                case 'k':
                    printf("\e[9m");
                    toSkip = 1;
                    break;
                
                // $
                case '$':
                    printf("$");
                    toSkip = 1;
                    break;
                
            }
            i += toSkip;
        } else {
            fwrite(&string[i], 1, 1, stdout);
        }
        i++;
    }
    return 0;
}