#include "binscan.h"

#include <stdbool.h>
#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>

bool selectBinFile(char selectedFile[MAX_FILENAME]) {
    char files[MAX_FILES][MAX_FILENAME];
    int count = 0;
    
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA("*.bin", &fd);

    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && count < MAX_FILES) {
                strncpy(files[count], fd.cFileName, MAX_FILENAME - 1);
                files[count][MAX_FILENAME - 1] = '\0';
                count++;
            }
        } while (FindNextFileA(h, &fd) && count < MAX_FILES);
        FindClose(h);
    }

    if (count == 0) {
        printf("Не найдено .bin файлов. Положите их рядом с .exe и запустите снова.\n");
        exit(1);
    }

    printf("Доступные файлы:\n");
    for (int i = 0; i < count; i++)
        printf("  [%d] %s\n", i + 1, files[i]);

    char input[MAX_FILENAME];
    printf("\nВведите номер или точное имя файла: ");
    scanf("%255s", input);

    int isNum = 1;
    for (int i = 0; input[i]; i++) {
        if (input[i] < '0' || input[i] > '9') {
            isNum = 0;
            break;
        }
    }

    int idx = isNum ? atoi(input) : 0;
    if (idx >= 1 && idx <= count) {
        strcpy(selectedFile, files[idx - 1]);
    } else {
        strcpy(selectedFile, input);
    }

    return true;
}