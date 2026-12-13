#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

void zadanie1(void);
void zadanie2(void);
void printValue(double x, int v);
void printArray(int a[7][7]);
void fillArray(double a[100][100], int n, int m, int v);
void showArray(double a[100][100], int n, int m, int v);
void search(double a[100][100], int n, int m, int v);
void calculate(int a[7][7]);
int pairs(int a[7][7]);
void maximum(int a[7][7]);

int main(void)
{
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    zadanie1();
    zadanie2();

    return 0;
}

void zadanie1(void)
{
    double a[100][100];
    int n, m, v;

    printf("Задание 1\n");
    printf("1 - Сумма индексов\n");
    printf("2 - Буквы\n");
    printf("3 - Дробные числа\n");
    printf("4 - Отношение\n");
    printf("5 - Случайные числа\n");
    printf("6 - Тысячи и единицы\n");

    printf("Выберите способ заполнения: ");
    if (scanf("%d", &v) != 1 || v < 1 || v > 6)
        return;

    printf("Введите количество строк и столбцов: ");
    if (scanf("%d%d", &n, &m) != 2)
        return;

    if (n < 1 || n > 100 || m < 1 || m > 100)
        return;

    if (v == 2 && m > 26)
        return;

    if (v == 6 && (n > 9 || m > 9))
        return;

    fillArray(a, n, m, v);
    showArray(a, n, m, v);
    search(a, n, m, v);
}

void fillArray(double a[100][100], int n, int m, int v)
{
    int i, j;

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
                    a[i][j] = (i * 10 + j) / 10.0;
                else
                    a[i][j] = (i * 100 + j) / 100.0;
            }

            if (v == 4)
                a[i][j] = (j + 1.0) / (j + 1);

            if (v == 5)
            {
                int start = i + 1;
                int end = j + 2;

                a[i][j] = (start * 100 + (end - start) *
                    (rand() % 101)) / 100.0;
            }

            if (v == 6)
                a[i][j] = (j + 1) * 1000 + i + 1;
        }
    }
}

void printValue(double x, int v)
{
    if (v == 2)
        printf("%8c", (int)x);
    else if (v == 3 || v == 5)
        printf("%8.2f", x);
    else
        printf("%8.0f", x);
}

void showArray(double a[100][100], int n, int m, int v)
{
    int i, j;

    printf("    ");

    for (j = 0; j < m; j++)
        printf("%8d", j);

    printf("\n");

    for (i = 0; i < n; i++)
    {
        printf("%3d|", i);

        for (j = 0; j < m; j++)
            printValue(a[i][j], v);

        printf("\n");
    }

    printf("Правый верхний: ");
    printValue(a[0][m - 1], v);

    printf("\nЛевый нижний: ");
    printValue(a[n - 1][0], v);

    printf("\nПравый нижний: ");
    printValue(a[n - 1][m - 1], v);

    printf("\nЛевый верхний: ");
    printValue(a[0][0], v);

    if (n >= 2)
    {
        printf("\nВторая строка: ");
        printValue(a[1][0], v);
    }

    if (m >= 2)
    {
        printf("\nПредпоследний столбец: ");
        printValue(a[0][m - 2], v);
    }
}

void search(double a[100][100], int n, int m, int v)
{
    int i, j, row, col, found = 0;
    double min, max, x;
    char letter;

    printf("\nВведите индекс строки и столбца: ");

    if (scanf("%d%d", &row, &col) != 2)
        return;

    if (row < 0 || row >= n || col < 0 || col >= m)
        return;

    min = a[row][0];

    for (j = 1; j < m; j++)
    {
        if (a[row][j] < min)
            min = a[row][j];
    }

    max = a[0][col];

    for (i = 1; i < n; i++)
    {
        if (a[i][col] > max)
            max = a[i][col];
    }

    printf("Минимум в строке: ");
    printValue(min, v);

    printf("\nМаксимум в столбце: ");
    printValue(max, v);

    printf("\nВведите значение для поиска на диагонали: ");

    if (v == 2)
    {
        if (scanf(" %c", &letter) != 1)
            return;

        x = letter;
    }
    else
    {
        if (scanf("%lf", &x) != 1)
            return;
    }

    for (i = 0; i < n && i < m; i++)
    {
        if (a[i][i] == x)
        {
            printf("Найдено в a[%d][%d]\n", i, i);
            found = 1;
        }
    }

    if (found == 0)
        printf("Элемент не найден\n");
}

void zadanie2(void)
{
    int a[7][7], b[7][7];
    int i, j, horizontal, vertical;

    printf("\nЗадание 2\n");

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

    calculate(a);

    horizontal = pairs(a);
    vertical = pairs(b);

    printf("Пар по строкам: %d\n", horizontal);
    printf("Пар по столбцам: %d\n", vertical);
    printf("Всего пар: %d\n", horizontal + vertical);

    maximum(a);
}

void printArray(int a[7][7])
{
    int i, j;

    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 7; j++)
            printf("%4d", a[i][j]);

        printf("\n");
    }
}

void calculate(int a[7][7])
{
    int i, j, sum, count;

    sum = 0;

    for (i = 0; i < 7; i++)
    {
        if (a[i][1] > 10)
            sum += a[i][1];
    }

    printf("1. Сумма элементов больше 10: %d\n", sum);

    sum = 0;

    for (j = 0; j < 7; j++)
    {
        if (a[2][j] <= 25)
            sum += a[2][j];
    }

    printf("2. Сумма элементов третьей строки: %d\n", sum);

    count = 0;

    for (j = 0; j < 7; j++)
    {
        if (a[0][j] != 0)
            count++;
    }

    printf("3. Количество ненулевых элементов: %d\n", count);

    count = 0;

    for (i = 0; i < 7; i++)
    {
        if (a[i][1] < -5)
            count++;
    }

    printf("4. Количество элементов меньше -5: %d\n", count);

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

    if (count > 0)
        printf("5. Среднее четных: %.2f\n", (double)sum / count);
    else
        printf("5. Четных элементов нет\n");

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

    if (count > 0)
        printf("6. Среднее кратных трем: %.2f\n", (double)sum / count);
    else
        printf("6. Кратных трем нет\n");

    sum = 0;

    for (j = 0; j < 7; j++)
    {
        if (a[4][j] < 0)
            sum += a[4][j];
    }

    printf("7. Сумма отрицательных элементов: %d\n", sum);
}

int pairs(int a[7][7])
{
    int i, j, count = 0;

    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 6; j++)
        {
            if (a[i][j] == a[i][j + 1])
                count++;
        }
    }

    return count;
}

void maximum(int a[7][7])
{
    int i, j, row;
    int col = 0, bestRow = 0;

    for (j = 0; j < 7; j++)
    {
        row = 0;

        for (i = 1; i < 7; i++)
        {
            if (a[i][j] >= a[row][j])
                row = i;
        }

        printf("Максимум столбца %d: a[%d][%d] = %d\n",
            j, row, j, a[row][j]);

        if (a[row][j] > a[bestRow][col])
        {
            bestRow = row;
            col = j;
        }
    }

    printf("Максимум массива: a[%d][%d] = %d\n",
        bestRow, col, a[bestRow][col]);
}