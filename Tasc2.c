#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

int main(void)
{
    setlocale(LC_ALL, "RUS");
    char in_name[100], out_name[110];
    FILE* fin, * fout;
    double x;
    int i, j, dot = -1, len;

    printf("Введите имя файла: ");
    scanf_s("%99s", in_name, (unsigned)sizeof(in_name));

    fin = fopen(in_name, "r");
    if (fin == NULL) {
        printf("Не удалось открыть файл\n");
        return 1;
    }

   
    for (len = 0; in_name[len] != '\0'; len++)
        if (in_name[len] == '.')
            dot = len;

    //input.dat -> inputparity1.dat
    for (i = 0, j = 0; i < len; i++) {
        if (i == dot) {
            out_name[j++] = 'p'; out_name[j++] = 'a'; out_name[j++] = 'r';
            out_name[j++] = 'i'; out_name[j++] = 't'; out_name[j++] = 'y';
            out_name[j++] = '1';
        }
        out_name[j++] = in_name[i];
    }
    if (dot < 0) {   
        out_name[j++] = 'p'; out_name[j++] = 'a'; out_name[j++] = 'r';
        out_name[j++] = 'i'; out_name[j++] = 't'; out_name[j++] = 'y';
        out_name[j++] = '1';
    }
    out_name[j] = '\0';

    fout = fopen(out_name, "w");

    while (fscanf(fin, "%lf", &x) == 1) {
        if (x > 100)
            x = x / 2;
        fprintf(fout, "%g\n", x);
    }

    fclose(fin);
    fclose(fout);
    printf("Результат записан в файл: %s\n", out_name);
    return 0;
}