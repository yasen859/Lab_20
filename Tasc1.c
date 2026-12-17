#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

int main() {
	FILE* in;
	setlocale(LC_ALL, ".UTB8");
	double a;
	double sum = 0.0; 
	double avg;
	int n = 0;
	in = fopen("temp.txt", "r");
	if (in == NULL) {
		printf("Íå óäàëîñü îòêðûòü ôàéë");
		return 1;
	}

	while (fscanf(in, "%lf", &a) == 1) {
		sum += a;
		n++;
	}
	fclose(in);

	avg = sum / n;
	printf("Êîëè÷åñòâî ÷èñåë â ôàéëå =  %d\n", n);
	printf("%Ñóììà ÷èñåë â ôàéëå = %.2f\n", sum);
	printf("%Ñðåäíåå àðèôìåòè÷åñêîå ÷èñåë â ôàéëå = %.2f\n", avg);
}
