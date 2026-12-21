#include <stdio.h>
#include <string.h>
#include <locale.h>

int main() {
    setlocale(LC_ALL, ".UTF8");
    FILE* in = fopen("winter.txt", "rb");
    if (!in) {
        perror("winter.txt");
        return 1;
    }

    char name[256];
    printf("Введите имя выходного файла: ");
    if (!fgets(name, sizeof name, stdin)) {
        fclose(in);
        return 1;
    }

    int i = 0;
    while (name[i] != '\0' && name[i] != '\n' && name[i] != '\r')
        i++;
    name[i] = '\0';


    FILE* out = fopen(name, "wb");
    if (!out) {
        perror(name);
        fclose(in);
        return 1;
    }

    /* Латинская 'o' — байт 0x6F, кириллическая 'о' в UTF-8 — 0xD0 0xBE */
    int c, d0 = 0;
    while ((c = fgetc(in)) != EOF) {
        if (d0 && c == 0xBE) {
            fputc(' ', out);
            d0 = 0;
            continue;
        }
        if (d0) {
            fputc(0xD0, out);
            d0 = 0;
        }
        if (c == 0xD0) {
            d0 = 1;
            continue;
        }
        fputc(c == 'o' ? ' ' : c, out);
    }
    if (d0) fputc(0xD0, out);

    fclose(out);
    fclose(in);
    printf("Готово: %s\n", name);
    return 0;
}