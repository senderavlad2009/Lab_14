#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <math.h>
//погрешность для сраение элементов типа double ждя функции поиска указаннного элемента в массиве
#define EPS 1e-9

//Заполнение массива значениями функции из лабы 8
double *full_elements(double* ptr_array, int n);

//Печать элементов массива
int put_elements(double* ptr_array, int n);

//Уменьшение на константу значения каждого элемента массива (лаба 11 вариант 7)
double* calc_elements(double* ptr_array, int n);

//Функция суммы элементов массива от индекса begin до end
double sum_elements(double* ptr_array, int begin, int end);

//Функция поиска заданного элемента в массиве
int find_element(double* ptr_array, int n, double element);

//Функция поиска значения минимального элемента массива 
//среди значений, попавших в заданный интервал значений (A,B)
double function(double* ptr_array, int n, double A, double B);


int main() {
	setlocale(LC_ALL, "RUS");
	int choice_menu;
	//массив для заданий
	double array[1000];
	// число элементо массива
	int size;
	//Индексы начала и конца суммирования элементов массива для задания 2
	int begin, end;
	//Элемент, который нужно найти в массиве (заданеи 2)
	double element;
	//Границы интервала для задания 3
	double A, B;
	
	printf("=============МЕНЮ============\n");

	do {
		printf("Выберите задание: (0 - выход из программы)\n");
		printf("[1] - Программа работы с массивом\n");
		printf("[2] - Дополнительные функции обработки массива\n");
		printf("[3] - Вариант 7: Поиск значения минимального элемента\n");
		printf("среди значений, попавших в заданный интервал значений (A,B)\n\n");
		scanf("%d", &choice_menu);

		switch (choice_menu) {
		case 1: {
			printf("Введите размер массива ( <= 1000):  \n");
			scanf("%d", &size);
			full_elements(array, size);
			put_elements(array, size);
			printf("Уменьшение каждого элемента масива на 2:\n");
			calc_elements(array, size);
			put_elements(array, size);
			printf("=============================\n");
			break;


		}
		case 2: {
			//Задание 2
			printf("Введите размер массива ( <= 1000):  \n");
			scanf("%d", &size);
			full_elements(array, size);
			printf("\nВведите индекс begin и end массива (задание 2):\n");
			scanf("%d%d", &begin, &end);
			printf("\n");
			double sum = sum_elements(array, begin, end);
			printf("Сумма элементов массива от индекса %d до %d равна %lf\n", begin, end, sum);
			printf("Какой элемент найти в массиве?\n");
			scanf("%lf", &element);
			int indx_find_elem = find_element(array, size, element);
			if (indx_find_elem == -1)
				printf("Такого элемента в массиве нет!\n");
			else printf("Индекс данного элемента: %d", indx_find_elem);
			printf("\n\n");
			printf("=============================\n");
			break;
		}
		case 3: {
			printf("Введите размер массива ( <= 1000):  \n");
			scanf("%d", &size);
			full_elements(array, size);
			printf("Введите значения A и B:\n");
			scanf("%lf%lf", &A, &B);
			if (A < B) {
				double res = function(array, size, A, B);
				printf("Минимальный элемент массива, из интервала от A до B равен %lf", res);
			}
			else printf("A должно быть меньше B");
			printf("\n=============================\n");
			break;
		}
		}
	} while (choice_menu != 0);
	printf("\n=============================\n");
	return 0;
}

double* full_elements(double* ptr_array, int n) {
	for (int i = 0, x = 0; i < n; i++, x++) {
		ptr_array[i] = x - 3 * pow(cos(1.04 * x), 2);
	}
}

int put_elements(double* ptr_array, int n) {
	int i = 0;
	for (i; i < n; i++) {
		printf("array[%d] = %lf\n", i, ptr_array[i]);
	}
	return i;
}

double* calc_elements(double* ptr_array, int n) {
	int i = 0;
	for (i; i < n; i++) {
		ptr_array[i] = ptr_array[i] - 2;
	}
	return i;
}

double sum_elements(double* ptr_array, int begin, int end) {
	double res = 0;
	for ( ; begin <= end; begin++) {
		res += ptr_array[begin];
	}
	return res;
}

int find_element(double* ptr_array, int n, double element) {
	int res = 0;
	int flag = 0;
	for (int i = 0;i < n; i++) {
		if (fabs(ptr_array[i] - element) < EPS) {
			res = i;
			if (res == i)
				flag = 1;
			break;
		}
	}
	if (flag == 1) return res;
	else return -1;
}

double function(double* ptr_array, int n, double A, double B) {
	double min = NAN;
	int flag = 0;

	for (int i = 0; i < n; i++) {
		double current = ptr_array[i];
		if (current > A && current < B) {
			if (flag == 0 || current < min) {
				min = current;
				flag = 1;
			}
		}
	}
	return min;
}

