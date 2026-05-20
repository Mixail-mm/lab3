#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include "mycalc.h"
#include "binscan.h"

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    char selectedFile[MAX_FILENAME];
    selectBinFile(selectedFile);

    FILE *f = fopen(selectedFile, "rb");
    if (!f) {
        printf("Не удалось открыть '%s'\n", selectedFile);
        return 1;
    }

    Node *list = NULL;
    TreeNode *tree = NULL;
    uint32_t min_t = UINT32_MAX, max_t = 0;
    int pts = 0;
    FlightRecord rec;

    while (fread(&rec, sizeof(FlightRecord), 1, f) == 1) {
        appendNode(&list, rec);
        tree = insertTree(tree, rec.alt_m);
        if (rec.timestamp_ms < min_t) min_t = rec.timestamp_ms;
        if (rec.timestamp_ms > max_t) max_t = rec.timestamp_ms;
        pts++;
    }
    fclose(f);

    if (pts == 0) {
        printf("Файл пуст или повреждён.\n");
        return 1;
    }

    float min_alt = findMinAlt(tree);
    float max_alt = findMaxAlt(tree);
    double duration = (double)(max_t - min_t) / 1000.0;

    char outputFilename[MAX_FILENAME];
    strcpy(outputFilename, selectedFile);
    char *dot = strrchr(outputFilename, '.');
    if (dot) *dot = '\0';
    strcat(outputFilename, "_output.txt");

    FILE *out = fopen(outputFilename, "w");
    if (out) {
        fprintf(out, "=== Статистика полёта ===\n");
        fprintf(out, "Файл: %s\n", selectedFile);
        fprintf(out, "Точек: %d\n", pts);
        fprintf(out, "Продолжительность: %.2f сек\n", duration);
        fprintf(out, "Мин. высота: %.2f м\n", min_alt);
        fprintf(out, "Макс. высота: %.2f м\n", max_alt);
        fclose(out);
        printf("Сохранено в %s\n", outputFilename);
    }

    printf("Точек: %d\n", pts);
    printf("Время: %.2f с\n", duration);
    printf("Максимальная высота: %.2f \n",max_alt);

    freeList(&list);
    freeTree(tree);

    return 0;
}