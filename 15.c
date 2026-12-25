#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <math.h>

#define N 10
#define M 7


void fill1(double a[][N], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            a[i][j] = i + j / 10.0;
        }
    }
}


void print1(double a[][N], int rows, int cols) {
    printf("     ");
    for (int j = 0; j < cols; j++)
        printf("%6d", j);
    printf("\n");

    for (int i = 0; i < rows; i++) {
        printf("%3d |", i);
        for (int j = 0; j < cols; j++)
            printf("%6.1f", a[i][j]);
        printf("\n");
    }
}


double minRow(double a[][N], int cols, int row) {
    double min = a[row][0];
    for (int j = 1; j < cols; j++) {
        if (a[row][j] < min)
            min = a[row][j];
    }
    return min;
}


double maxCol(double a[][N], int rows, int col) {
    double max = a[0][col];
    for (int i = 1; i < rows; i++) {
        if (a[i][col] > max)
            max = a[i][col];
    }
    return max;
}


int findDiag(double a[][N], int rows, int cols, double x) {
    for (int i = 0; i < rows && i < cols; i++) {
        if (fabs(a[i][i] - x) < 0.000001)
            return i;
    }
    return -1;
}

void task1(void) {
    double a[N][N];
    int rows, cols, row, col;
    double x;

    printf("\nЗадание 1. Вариант 3\n");
    printf("Введите количество строк и столбцов (1-10): ");
    if (scanf("%d %d", &rows, &cols) != 2 ||
        rows < 1 || rows > N || cols < 1 || cols > N) {
        printf("Неверный размер массива.\n");
        return;
    }

    fill1(a, rows, cols);
    print1(a, rows, cols);
    printf("Правый нижний элемент: %.1f\n", a[rows - 1][cols - 1]);

    printf("Введите индекс строки для поиска минимума: ");
    if (scanf("%d", &row) != 1 || row < 0 || row >= rows) {
        printf("Неверный индекс строки.\n");
        return;
    }
    printf("Минимум строки: %.1f\n", minRow(a, cols, row));

    printf("Введите индекс столбца для поиска максимума: ");
    if (scanf("%d", &col) != 1 || col < 0 || col >= cols) {
        printf("Неверный индекс столбца.\n");
        return;
    }
    printf("Максимум столбца: %.1f\n", maxCol(a, rows, col));

    printf("Введите число для поиска на диагонали: ");
    if (scanf("%lf", &x) != 1)
        return;
    int index = findDiag(a, rows, cols, x);
    if (index == -1)
        printf("Число на диагонали не найдено.\n");
    else
        printf("Число найдено: [%d][%d]\n", index, index);
}


void fill2(int a[][M]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++)
            a[i][j] = rand() % 21 - 10;
    }
}

void print2(int a[][M]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++)
            printf("%4d", a[i][j]);
        printf("\n");
    }
}


void transpose(int a[][M], int b[][M]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++)
            b[j][i] = a[i][j];
    }
}

void calc2(int a[][M]) {
    int sum1 = 0, sum2 = 0, sum5 = 0, sum6 = 0, sum7 = 0;
    int count3 = 0, count4 = 0, count5 = 0, count6 = 0;

    for (int i = 0; i < M; i++) {
        if (a[i][1] > 10)
            sum1 += a[i][1];
        if (a[2][i] <= 25)
            sum2 += a[2][i];
        if (a[0][i] != 0)
            count3++;
        if (a[i][1] < -5)
            count4++;
        if (a[i][2] % 2 == 0) {
            sum5 += a[i][2];
            count5++;
        }
        if (a[3][i] % 3 == 0) {
            sum6 += a[3][i];
            count6++;
        }
        if (a[4][i] < 0)
            sum7 += a[4][i];
    }

    printf("\n2.2. Результаты вычислений:\n");
    printf("1. Сумма элементов второго столбца > 10: %d\n", sum1);
    printf("2. Сумма элементов третьей строки <= 25: %d\n", sum2);
    printf("3. Количество ненулевых в первой строке: %d\n", count3);
    printf("4. Количество элементов второго столбца < -5: %d\n", count4);
    if (count5 != 0)
        printf("5. Среднее четных третьего столбца: %.2f\n", (double)sum5 / count5);
    else
        printf("5. Четных элементов нет.\n");
    if (count6 != 0)
        printf("6. Среднее кратных трем четвертой строки: %.2f\n", (double)sum6 / count6);
    else
        printf("6. Элементов, кратных трем, нет.\n");
    printf("7. Сумма отрицательных пятой строки: %d\n", sum7);
}

void pairs(int a[][M]) {
    int row = 0, col = 0;
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            if (j < M - 1 && a[i][j] == a[i][j + 1])
                row++;
            if (i < M - 1 && a[i][j] == a[i + 1][j])
                col++;
        }
    }
    printf("\n2.3. Одинаковые соседние элементы:\n");
    printf("Пар в строках: %d\n", row);
    printf("Пар в столбцах: %d\n", col);
    printf("Всего пар: %d\n", row + col);
}

void maxIndex(int a[][M]) {
    int row = 0, col = 0;
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            if (a[i][j] >= a[row][col]) {
                row = i;
                col = j;
            }
        }
    }
    printf("\n2.4. Максимум: %d\n", a[row][col]);
    printf("Индексы: [%d][%d]\n", row, col);
}

void task2(void) {
    int a[M][M], b[M][M];
    printf("\nЗадание 2\n");
    fill2(a);
    printf("Исходный массив:\n");
    print2(a);
    transpose(a, b);
    printf("Транспонированный массив:\n");
    print2(b);
    calc2(a);
    pairs(a);
    maxIndex(a);
}

int fill3(double a[][5]) {
    for (int i = 0; i < 3; i++) {
        printf("Введите 5 чисел для строки %d: ", i + 1);
        for (int j = 0; j < 5; j++) {
            if (scanf("%lf", &a[i][j]) != 1)
                return 0;
        }
    }
    return 1;
}

double average(double a[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += a[i];
    return sum / n;
}

double averageAll(double a[][5]) {
    double sum = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++)
            sum += a[i][j];
    }
    return sum / 15;
}

double maxAll(double a[][5]) {
    double max = a[0][0];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            if (a[i][j] > max)
                max = a[i][j];
        }
    }
    return max;
}

void print3(double a[][5]) {
    printf("\nМассив 3 x 5:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++)
            printf("%8.2f", a[i][j]);
        printf("\n");
    }
    for (int i = 0; i < 3; i++)
        printf("Среднее строки %d: %.2f\n", i + 1, average(a[i], 5));
    printf("Среднее всех элементов: %.2f\n", averageAll(a));
    printf("Максимальный элемент: %.2f\n", maxAll(a));
}

void task3(void) {
    double a[3][5];
    printf("\nЗадание 3. Индивидуальное задание\n");
    if (fill3(a))
        print3(a);
    else
        printf("Ошибка ввода.\n");
}

int main(void) {
    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned)time(NULL));

    printf("Практическая работа №15\n");
    task1();
    task2();
    task3();
    return 0;
}