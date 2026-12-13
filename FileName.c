#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

void zadanie1();
void zadanie2();
void printArray(int a[7][7]);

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
    double a[100][100];
    double min, max, x;
    int n, m, i, j, v, k = 0;
    int row, col;
    char c;

    printf("Введите количество строк и столбцов: ");
    scanf("%d%d", &n, &m);

    if (n < 1 || n > 100 || m < 1 || m > 100)
        return;

    printf("Введите способ заполнения (1-6): ");
    scanf("%d", &v);

    if (v < 1 || v > 6)
        return;

    if (v == 2 && m > 26)
        return;

    if (v == 6 && (n > 9 || m > 9))
        return;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            if (v == 1)
                a[i][j] = i + j;

            if (v == 2)
                a[i][j] = 'A' + j;

            if (v == 3)
            {
                if (j < 10)
                    a[i][j] = i + j / 10.0;
                else
                    a[i][j] = i + j / 100.0;
            }

            if (v == 4)
                a[i][j] = (j + 1.0) / (j + 1);

            if (v == 5)
                a[i][j] = i + 1 + (j - i + 1) * (rand() % 101) / 100.0;

            if (v == 6)
                a[i][j] = (j + 1) * 1000 + i + 1;
        }
    }

    printf("    ");

    for (j = 0; j < m; j++)
        printf("%8d", j);

    printf("\n");

    for (i = 0; i < n; i++)
    {
        printf("%4d", i);

        for (j = 0; j < m; j++)
        {
            if (v == 2)
                printf("%8c", (int)a[i][j]);
            else
                printf("%8g", a[i][j]);
        }

        printf("\n");
    }

    if (v == 2)
    {
        printf("Правый верхний: %c\n", (int)a[0][m - 1]);
        printf("Левый нижний: %c\n", (int)a[n - 1][0]);
        printf("Правый нижний: %c\n", (int)a[n - 1][m - 1]);
        printf("Левый верхний: %c\n", (int)a[0][0]);

        if (n > 1)
            printf("Вторая строка: %c\n", (int)a[1][0]);

        if (m > 1)
            printf("Предпоследний столбец: %c\n", (int)a[0][m - 2]);
    }
    else
    {
        printf("Правый верхний: %g\n", a[0][m - 1]);
        printf("Левый нижний: %g\n", a[n - 1][0]);
        printf("Правый нижний: %g\n", a[n - 1][m - 1]);
        printf("Левый верхний: %g\n", a[0][0]);

        if (n > 1)
            printf("Вторая строка: %g\n", a[1][0]);

        if (m > 1)
            printf("Предпоследний столбец: %g\n", a[0][m - 2]);
    }

    printf("Введите индекс строки: ");
    scanf("%d", &row);

    printf("Введите индекс столбца: ");
    scanf("%d", &col);

    if (row < 0 || row >= n || col < 0 || col >= m)
        return;

    min = a[row][0];

    for (j = 0; j < m; j++)
    {
        if (a[row][j] < min)
            min = a[row][j];
    }

    max = a[0][col];

    for (i = 0; i < n; i++)
    {
        if (a[i][col] > max)
            max = a[i][col];
    }

    if (v == 2)
    {
        printf("Минимум: %c\n", (int)min);
        printf("Максимум: %c\n", (int)max);
    }
    else
    {
        printf("Минимум: %g\n", min);
        printf("Максимум: %g\n", max);
    }

    printf("Введите значение для поиска: ");

    if (v == 2)
    {
        scanf(" %c", &c);
        x = c;
    }
    else
        scanf("%lf", &x);

    for (i = 0; i < n && i < m; i++)
    {
        if (a[i][i] - x < 0.00001 && x - a[i][i] < 0.00001)
        {
            printf("Найден элемент [%d][%d]\n", i, i);
            k++;
        }
    }

    if (k == 0)
        printf("Элемент не найден\n");
}

void zadanie2()
{
    int a[7][7], b[7][7];
    int i, j, sum, count;
    int k1 = 0, k2 = 0;
    int max, row, col;

    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 7; j++)
        {
            a[i][j] = rand() % 21 - 10;
            b[j][i] = a[i][j];
        }
    }

    printf("Исходный массив:\n");
    printArray(a);

    printf("Транспонированный массив:\n");
    printArray(b);

    sum = 0;

    for (i = 0; i < 7; i++)
    {
        if (a[i][1] > 10)
            sum += a[i][1];
    }

    printf("1. Сумма: %d\n", sum);

    sum = 0;

    for (j = 0; j < 7; j++)
    {
        if (a[2][j] <= 25)
            sum += a[2][j];
    }

    printf("2. Сумма: %d\n", sum);

    count = 0;

    for (j = 0; j < 7; j++)
    {
        if (a[0][j] != 0)
            count++;
    }

    printf("3. Количество: %d\n", count);

    count = 0;

    for (i = 0; i < 7; i++)
    {
        if (a[i][1] < -5)
            count++;
    }

    printf("4. Количество: %d\n", count);

    sum = 0;
    count = 0;

    for (i = 0; i < 7; i++)
    {
        if (a[i][2] % 2 == 0)
        {
            sum += a[i][2];
            count++;
        }
    }

    if (count != 0)
        printf("5. Среднее: %.2f\n", (float)sum / count);
    else
        printf("5. Нет четных элементов\n");

    sum = 0;
    count = 0;

    for (j = 0; j < 7; j++)
    {
        if (a[3][j] % 3 == 0)
        {
            sum += a[3][j];
            count++;
        }
    }

    if (count != 0)
        printf("6. Среднее: %.2f\n", (float)sum / count);
    else
        printf("6. Нет кратных трем\n");

    sum = 0;

    for (j = 0; j < 7; j++)
    {
        if (a[4][j] < 0)
            sum += a[4][j];
    }

    printf("7. Сумма: %d\n", sum);

    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 6; j++)
        {
            if (a[i][j] == a[i][j + 1])
                k1++;

            if (a[j][i] == a[j + 1][i])
                k2++;
        }
    }

    printf("Пар в строках: %d\n", k1);
    printf("Пар в столбцах: %d\n", k2);
    printf("Всего пар: %d\n", k1 + k2);

    max = a[0][0];
    row = 0;
    col = 0;

    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 7; j++)
        {
            if (a[i][j] >= max)
            {
                max = a[i][j];
                row = i;
                col = j;
            }
        }
    }

    printf("Максимальный элемент: %d\n", max);
    printf("Координаты: [%d][%d]\n", row, col);
}

void printArray(int a[7][7])
{
    int i, j;

    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 7; j++)
        {
            printf("%4d", a[i][j]);
        }

        printf("\n");
    }
}