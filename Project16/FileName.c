#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <time.h>

// Заполнение массива значениями функции из работы 14
double* full_elements(double* ptr_array, int size) {
    double h = (2.2 - 0.2) / (size - 1);
    for (int i = 0; i < size; i++) {
        double x = 0.2 + i * h;
        ptr_array[i] = 1.8 * x * x - sin(10 * x);
    }
    return ptr_array;
}

// Замена отрицательных элементов нулями
double* calc_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        if (ptr_array[i] < 0)
            ptr_array[i] = 0;
    }
    return ptr_array;
}

// Вывод массива
int put_elements(double* ptr_array, int size) {
    if (size == 0)
        printf("Массив пуст.\n");
    for (int i = 0; i < size; i++)
        printf("[%d] = %.6f\n", i, ptr_array[i]);
    return size;
}

// Удаление K элементов начиная с индекса pos
int delete_k(double* a, int size, int pos, int k) {
    for (int i = pos; i < size - k; i++)
        a[i] = a[i + k];
    return size - k;
}

// Поиск индекса первого минимального элемента
int min_index(double* a, int size) {
    int min = 0;
    for (int i = 1; i < size; i++) {
        if (a[i] < a[min])
            min = i;
    }
    return min;
}

// Поиск индекса первого максимального элемента
int max_index(double* a, int size) {
    int max = 0;
    for (int i = 1; i < size; i++) {
        if (a[i] > a[max])
            max = i;
    }
    return max;
}

// Вставка K значений -999 после минимального элемента
// Память под дополнительные элементы выделяется до вызова
int insert_k(double* a, int size, int k) {
    int min = min_index(a, size);
    for (int i = size - 1; i > min; i--)
        a[i + k] = a[i];
    for (int i = 1; i <= k; i++)
        a[min + i] = -999;
    return size + k;
}

// Ввод массива с клавиатуры
int input_elements(double* a, int size, char name) {
    printf("Введите массив %c: ", name);
    for (int i = 0; i < size; i++)
        if (scanf("%lf", &a[i]) != 1)
            return 0;
    return 1;
}

// Вариант 27. Формирование массива D
int make_d(double* a, double* b, double* c, double* d, int size) {
    int min_a = min_index(a, size);
    int min_b = min_index(b, size);
    int min_c = min_index(c, size);
    int max_c = max_index(c, size);
    int n = 0;

    // A: от начала до минимума
    for (int i = 0; i < min_a; i++)
        d[n++] = a[i];

    // B: от конца до минимума
    for (int i = size - 1; i > min_b; i--)
        d[n++] = b[i];

    // C: от максимума до минимума включительно
    if (max_c <= min_c) {
        for (int i = max_c; i <= min_c; i++)
            d[n++] = c[i];
    }
    else {
        for (int i = max_c; i >= min_c; i--)
            d[n++] = c[i];
    }
    return n;
}

int task1(void) {
    int n;
    printf("\nЗадание 1. Введите размер массива (2-1000): ");
    if (scanf("%d", &n) != 1 || n < 2 || n > 1000)
        return 0;

    double* a = (double*)malloc(n * sizeof(double));
    double* b = (double*)malloc(n * sizeof(double));
    if (a == NULL || b == NULL) {
        free(a);
        free(b);
        return 0;
    }

    full_elements(a, n);
    for (int i = 0; i < n; i++)
        b[i] = a[i];
    calc_elements(b, n);

    printf("Исходный массив:\n");
    put_elements(a, n);
    printf("После замены отрицательных элементов:\n");
    put_elements(b, n);
    free(a);
    free(b);
    return 1;
}

int task2(void) {
    int n, pos, k;
    printf("\nЗадание 2. Введите размер массива (1-1000): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 1000)
        return 0;
    double* a = (double*)malloc(n * sizeof(double));
    if (a == NULL)
        return 0;

    for (int i = 0; i < n; i++)
        a[i] = -1.0 + 2.0 * rand() / RAND_MAX;
    put_elements(a, n);

    printf("2.1. Введите индекс начала удаления и K: ");
    if (scanf("%d %d", &pos, &k) != 2 || pos < 0 || pos >= n || k < 1 || k > n - pos) {
        free(a);
        return 0;
    }
    n = delete_k(a, n, pos, k);
    put_elements(a, n);
    if (n == 0) {
        printf("Вставка невозможна: массив пуст.\n");
        free(a);
        return 1;
    }

    printf("2.2. Сколько элементов -999 вставить после минимума (1-1000)? ");
    if (scanf("%d", &k) != 1 || k < 1 || k > 1000) {
        free(a);
        return 0;
    }
    double* temp = (double*)realloc(a, (n + k) * sizeof(double));
    if (temp == NULL) {
        free(a);
        return 0;
    }
    a = temp;
    n = insert_k(a, n, k);
    put_elements(a, n);
    free(a);
    return 1;
}

int task3(void) {
    int n;
    printf("\nДЗ. Вариант 27. Введите общий размер массивов (1-1000): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 1000)
        return 0;
    double* a = (double*)malloc(n * sizeof(double));
    double* b = (double*)malloc(n * sizeof(double));
    double* c = (double*)malloc(n * sizeof(double));
    double* d = (double*)malloc(3 * n * sizeof(double));

    int ok = a != NULL && b != NULL && c != NULL && d != NULL;
    if (ok)
        ok = input_elements(a, n, 'A') && input_elements(b, n, 'B') && input_elements(c, n, 'C');
    if (ok) {
        int size = make_d(a, b, c, d, n);
        printf("Массив D (%d элементов):\n", size);
        put_elements(d, size);
    }
    free(a);
    free(b);
    free(c);
    free(d);
    return ok;
}

int main(void) {
    setlocale(LC_ALL, "RUS");
    srand((unsigned)time(NULL));

    printf("Практическая работа №16\n");
    if (!task1() || !task2() || !task3()) {
        printf("Ошибка ввода или выделения памяти.\n");
        return 1;
    }
    return 0;
}
