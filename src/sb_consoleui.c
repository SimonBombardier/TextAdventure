#include <stdio.h>
#ifdef _WIN32
        #include <windows.h>
#endif

void sb_initconsole(){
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

int clearscreen(){
    return printf("\e[2J");
}