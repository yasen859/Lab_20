#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

int main() {
	FILE* in;
	setlocale(LC_ALL, ".UTF8");
	double a;
	double sum = 0.0; 
	double avg;
	int n = 0;
	in = fopen("temp.txt", "r");
	if (in == NULL) {
		printf("Не удалось открыть файл");
		return 1;
	}

	while (fscanf(in, "%lf", &a) == 1) {
		sum += a;
		n++;
	}
	fclose(in);

	avg = sum / n;
	printf("Количество чисел в файле =  %d\n", n);
	printf("Сумма чисел в файле = %.2f\n", sum);
	printf("Среднее арифметическое чисел в файле = %.2f\n", avg);
}
