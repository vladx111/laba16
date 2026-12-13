#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

void zadanie1();
void zadanie2();
double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
int delete_k(double* ptr_array, int size, int k);
int insert_k(double* ptr_array, int size, int k);

int main()
{
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    zadanie1();
    zadanie2();

    return 0;
}

void zadanie1()
{
    double* a, * b;
    int size;

    printf("Введите размер массива: ");
    scanf("%d", &size);

    if (size <= 0)
        return;

    a = (double*)malloc(size * sizeof(double));

    if (a == NULL)
    {
        puts("Ошибка");
        return;
    }

    full_elements(a, size);

    printf("Исходный массив:\n");
    put_elements(a, size);

    b = calc_elements(a, size);

    if (b == NULL)
    {
        free(a);
        return;
    }

    printf("Измененный массив:\n");
    put_elements(b, size);

    free(a);
    free(b);
}

double* full_elements(double* ptr_array, int size)
{
    int i;

    for (i = 0; i < size; i++)
    {
        ptr_array[i] = i * i;
    }

    return ptr_array;
}

double* calc_elements(double* ptr_array, int size)
{
    double* b;
    int i;

    b = (double*)malloc(size * sizeof(double));

    if (b == NULL)
        return NULL;

    for (i = 0; i < size; i++)
    {
        b[i] = ptr_array[i];
    }

    for (i = 1; i < size; i += 2)
    {
        b[i]++;
    }

    return b;
}

int put_elements(double* ptr_array, int size)
{
    int i;

    for (i = 0; i < size; i++)
    {
        printf("%.2f ", ptr_array[i]);
    }

    printf("\n");

    return 0;
}

void zadanie2()
{
    double* a;
    int size, i, k, n, min;

    printf("Введите размер массива: ");
    scanf("%d", &size);

    if (size <= 0)
        return;

    a = (double*)malloc(size * sizeof(double));

    if (a == NULL)
    {
        puts("Ошибка");
        return;
    }

    for (i = 0; i < size; i++)
    {
        a[i] = (rand() % 201 - 100) / 100.0;
    }

    printf("Исходный массив:\n");
    put_elements(a, size);

    printf("Введите номер элемента: ");
    scanf("%d", &n);

    printf("Сколько элементов удалить: ");
    scanf("%d", &k);

    n--;

    if (n < 0 || k < 0 || n + k > size || k >= size)
    {
        printf("Ошибка ввода\n");
        free(a);
        return;
    }

    for (i = 0; i < k; i++)
    {
        size = delete_k(a, size, n);
    }

    printf("После удаления:\n");
    put_elements(a, size);

    min = 0;

    for (i = 1; i < size; i++)
    {
        if (a[i] < a[min])
            min = i;
    }

    for (i = 0; i < k; i++)
    {
        size = insert_k(a, size, min + 1);
    }

    printf("После вставки:\n");
    put_elements(a, size);

    free(a);
}

int delete_k(double* ptr_array, int size, int k)
{
    int i;

    for (i = k; i < size - 1; i++)
    {
        ptr_array[i] = ptr_array[i + 1];
    }

    return size - 1;
}

int insert_k(double* ptr_array, int size, int k)
{
    int i;

    for (i = size; i > k; i--)
    {
        ptr_array[i] = ptr_array[i - 1];
    }

    ptr_array[k] = -999;

    return size + 1;
}