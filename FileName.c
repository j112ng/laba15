#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <time.h>

void task_one();
void task_two();
void homework();

int main() {
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    task_one();
    task_two();
    homework();

    return 0;
}

void task_one() {
    int rows, cols;
    int arr[100][100];

    puts("Введите размер массива, строки и столбцы (от 2 до 100):");
    scanf("%d %d", &rows, &cols);

    if (rows < 2 || rows > 100) {
        return;
    }
    if (cols < 2 || cols > 100) {
        return;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            arr[i][j] = (j + 1) * 1000 + (i + 1);
        }
    }

    puts("\nВывод таблицы:");
    printf("     ");
    for (int j = 0; j < cols; j++) {
        printf("%6d", j);
    }
    printf("\n");

    for (int i = 0; i < rows; i++) {
        printf("%3d |", i);
        for (int j = 0; j < cols; j++) {
            printf("%6d", arr[i][j]);
        }
        printf("\n");
    }

    printf("\nЭлемент из предпоследнего столбца (arr[0][%d]): %d\n", cols - 2, arr[0][cols - 2]);

    int r;
    printf("\nВведите индекс строки (от 0 до %d) для поиска минимума: ", rows - 1);
    scanf("%d", &r);
    if (r >= 0 && r < rows) {
        int min = arr[r][0];
        for (int j = 1; j < cols; j++) {
            if (arr[r][j] < min) {
                min = arr[r][j];
            }
        }
        printf("Минимальный элемент в строке %d: %d\n", r, min);
    }
    else {
        puts("Некорректный индекс строки.");
    }

    int c;
    printf("\nВведите индекс столбца (от 0 до %d) для поиска максимума: ", cols - 1);
    scanf("%d", &c);
    if (c >= 0 && c < cols) {
        int max = arr[0][c];
        for (int i = 1; i < rows; i++) {
            if (arr[i][c] > max) {
                max = arr[i][c];
            }
        }
        printf("Максимальный элемент в столбце %d: %d\n", c, max);
    }
    else {
        puts("Некорректный индекс столбца.");
    }

    int target;
    printf("\nВведите значение для поиска на главной диагонали: ");
    scanf("%d", &target);

    int min_dim = (rows < cols) ? rows : cols;
    int found = 0;
    for (int i = 0; i < min_dim; i++) {
        if (arr[i][i] == target) {
            printf("Значение %d найдено на главной диагонали в ячейке arr[%d][%d]\n", target, i, i);
            found = 1;
        }
    }
    if (found == 0) {
        printf("Значение %d на главной диагонали не найдено.\n", target);
    }

    printf("\n");
}

void task_two() {
    int arr[7][7];
    int trans[7][7];

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            arr[i][j] = rand() % 21 - 10;
            trans[j][i] = arr[i][j];
        }
    }

    puts("\nИсходный массив (7x7):");
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            printf("%5d", arr[i][j]);
        }
        printf("\n");
    }

    puts("\nТранспонированный массив (7x7):");
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            printf("%5d", trans[i][j]);
        }
        printf("\n");
    }

    int sum = 0;
    int count = 0;
    for (int j = 0; j < 7; j++) {
        if (arr[3][j] != 0 && arr[3][j] % 3 == 0) {
            sum += arr[3][j];
            count++;
        }
    }

    if (count > 0) {
        double avg = (double)sum / count;
        printf("\nСреднее арифметическое элементов 4-й строки, кратных 3: %.2lf\n", avg);
    }
    else {
        puts("\nВ 4-й строке нет ненулевых элементов, кратных 3.");
    }

    printf("\n");
}

void homework() {
    int house[12][4];
    int floor_sum[12];

    puts("Количество жильцов по этажам и квартирам:");
    printf("         ");
    for (int j = 0; j < 4; j++) {
        printf(" Кв.%d", j + 1);
    }
    printf(" | Всего\n");

    for (int i = 0; i < 12; i++) {
        int sum = 0;
        printf("Этаж %2d |", i + 1);
        for (int j = 0; j < 4; j++) {
            house[i][j] = rand() % 6;
            sum += house[i][j];
            printf("%5d", house[i][j]);
        }
        floor_sum[i] = sum;
        printf(" | %2d\n", sum);
    }

    int min_people = floor_sum[0];
    int min_floor = 0;
    for (int i = 1; i < 12; i++) {
        if (floor_sum[i] < min_people) {
            min_people = floor_sum[i];
            min_floor = i;
        }
    }

    printf("\nМеньше всего людей проживает на %d этаже (%d чел.).\n", min_floor + 1, min_people);
}
