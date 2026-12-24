#include <stdio.h>

int main(void)
{
    char name[64], out[64];
    char *p, *q;
    double x;
    FILE *f, *g;

    printf("Введите имя файла: ");
    scanf("%63s", name);

    f = fopen(name, "r");
    if (f == NULL) {
        printf("Не удалось открыть файл\n");
        return 1;
    }

    for (p = name, q = out; *p != 0 && *p != '.'; p++, q++)
        *q = *p;
    *q++ = 'h';
    *q++ = 'a';
    *q++ = 'l';
    *q++ = 'f';
    while ((*q++ = *p++) != 0)
        ;

    g = fopen(out, "w");

    while (fscanf(f, "%lf", &x) == 1) {
        if (x > 100)
            x /= 2;
        fprintf(g, "%g\n", x);
    }

    fclose(f);
    fclose(g);
    printf("Результат в файле %s\n", out);
    return 0;
}
