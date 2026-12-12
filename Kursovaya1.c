#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

#define SCREENW 60
#define SCREENH 20

typedef double (*TFun)(double);

double Y(double x);
double V(double x);
int check_odz(TFun f, double x);
void print_row(TFun f, double x);
void print_table(TFun f, double x_start, double x_end, double step);
void plot_func(TFun f, double x_start, double x_end);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");

    TFun f = NULL;
    int menu = -1, choice, range_mode, sub_mode, n, i;
    double x, x_start, x_end, step;

    printf("--- Вариант 27. Селиванов Эрик Микаелевич ---\n");

    while (menu != 0)
    {
        printf("\n-------------------------\n");
        printf("1. Значение функции в точке\n");
        printf("2. Таблица значений на промежутке\n");
        printf("3. Построение графика функции\n");
        printf("4. Подзадача 2 (режимы расчета)\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");

        if (scanf("%d", &menu) != 1 || menu < 0 || menu > 4)
        {
            printf("Ошибка ввода!\n");
            while (getchar() != '\n');
            menu = -1;
            continue;
        }

        if (menu == 0) break;

        printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
        if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2))
        {
            printf("Ошибка: нужно выбрать 1 или 2!\n");
            while (getchar() != '\n');
            continue;
        }

        if (choice == 1) f = Y;
        else f = V;

        if (menu == 2 || menu == 3)
        {
            printf("Промежуток (1 - стандартный [-5; 5], 2 - ввести вручную): ");
            if (scanf("%d", &range_mode) != 1 || (range_mode != 1 && range_mode != 2))
            {
                printf("Ошибка ввода!\n");
                while (getchar() != '\n');
                continue;
            }

            if (range_mode == 1)
            {
                x_start = -5.0;
                x_end = 5.0;
            }
            else
            {
                printf("Введите X_start и X_end: ");
                if (scanf("%lf %lf", &x_start, &x_end) != 2 || x_start >= x_end)
                {
                    printf("Ошибка: X_start должно быть меньше X_end!\n");
                    while (getchar() != '\n');
                    continue;
                }
            }
        }

        switch (menu)
        {
        case 1:
            printf("Введите X: ");
            if (scanf("%lf", &x) != 1)
            {
                printf("Ошибка ввода числа!\n");
                while (getchar() != '\n');
                continue;
            }
            print_row(f, x);
            break;

        case 2:
            printf("Введите шаг: ");
            if (scanf("%lf", &step) != 1 || step <= 0.0)
            {
                printf("Ошибка: шаг должен быть больше 0!\n");
                while (getchar() != '\n');
                continue;
            }
            print_table(f, x_start, x_end, step);
            break;

        case 3:
            plot_func(f, x_start, x_end);
            break;

        case 4:
            printf("\nРежим (1 - набор x, 2 - 10 шагов от x_min, 3 - N случайных): ");
            if (scanf("%d", &sub_mode) != 1 || sub_mode < 1 || sub_mode > 3)
            {
                printf("Ошибка выбора режима!\n");
                while (getchar() != '\n');
                continue;
            }

            if (sub_mode == 1)
            {
                printf("Количество значений: ");
                if (scanf("%d", &n) != 1 || n <= 0)
                {
                    printf("Ошибка ввода!\n");
                    while (getchar() != '\n');
                    continue;
                }
                for (i = 0; i < n; i++)
                {
                    printf("Введите x[%d]: ", i + 1);
                    if (scanf("%lf", &x) != 1)
                    {
                        printf("Ошибка ввода!\n");
                        while (getchar() != '\n');
                        i--;
                        continue;
                    }
                    print_row(f, x);
                }
            }
            else if (sub_mode == 2)
            {
                printf("Введите x_min и шаг dx: ");
                if (scanf("%lf %lf", &x_start, &step) != 2 || step <= 0.0)
                {
                    printf("Ошибка ввода!\n");
                    while (getchar() != '\n');
                    continue;
                }
                printf("\n-------------------------\n|    X     |   Результат |\n-------------------------\n");
                for (i = 0; i < 10; i++)
                {
                    print_row(f, x_start + i * step);
                }
                printf("-------------------------\n");
            }
            else
            {
                printf("Введите x_min, x_max и количество N: ");
                if (scanf("%lf %lf %d", &x_start, &x_end, &n) != 3 || x_start >= x_end || n <= 0)
                {
                    printf("Ошибка ввода!\n");
                    while (getchar() != '\n');
                    continue;
                }
                printf("\n-------------------------\n|    X     |   Результат |\n-------------------------\n");
                for (i = 0; i < n; i++)
                {
                    x = x_start + ((double)rand() / RAND_MAX) * (x_end - x_start);
                    print_row(f, x);
                }
                printf("-------------------------\n");
            }
            break;
        }
    }

    system("pause");
    return 0;
}

double Y(double x)
{
    return (3.0 + exp(x - 1.0)) / (1.0 + x * x * fabs(3.141592653589793 - tan(1.0 / x)));
}

double V(double x)
{
    if (x <= -4.0)
        return (sin(3.0 * x) + x * x) / pow(1.0 + x * x, 1.0 / 3.0);
    else if (x <= 3.0)
        return sqrt(x * x + 4.0);
    else
        return fabs(x - exp(-4.0));
}

int check_odz(TFun f, double x)
{
    if (f == Y)
    {
        if (fabs(x) < 1e-9 || fabs(cos(1.0 / x)) < 1e-9 || x > 700.0)
            return 0;
    }
    return 1;
}

void print_row(TFun f, double x)
{
    if (check_odz(f, x) == 0)
        printf("| %8.3lf |    Ошибка ОДЗ |\n", x);
    else
        printf("| %8.3lf | %11.4lf |\n", x, f(x));
}

void print_table(TFun f, double x_start, double x_end, double step)
{
    double x;
    printf("\n-------------------------\n|    X     |   Результат |\n-------------------------\n");
    for (x = x_start; x <= x_end + 1e-12; x += step)
    {
        print_row(f, x);
    }
    printf("-------------------------\n");
}

void plot_func(TFun f, double x_start, double x_end)
{
    char screen[SCREENW][SCREENH];
    double y[SCREENW];
    int valid[SCREENW];
    double ymin = 0.0, ymax = 0.0, hx = (x_end - x_start) / (SCREENW - 1), hy, x;
    int i, j, xz, yz, has_val = 0;

    for (i = 0; i < SCREENW; ++i)
    {
        x = x_start + i * hx;
        valid[i] = check_odz(f, x);
        if (valid[i] == 1)
        {
            y[i] = f(x);
            if (has_val == 0) { ymin = ymax = y[i]; has_val = 1; }
            if (y[i] < ymin) ymin = y[i];
            if (y[i] > ymax) ymax = y[i];
        }
    }

    if (has_val == 0)
    {
        printf("Нет допустимых точек для графика!\n");
        return;
    }

    if (fabs(ymax - ymin) < 1e-9) ymax = ymin + 1.0;
    hy = (ymax - ymin) / (SCREENH - 1);
    yz = (int)floor(ymax / hy + 0.5);
    xz = (int)floor((0.0 - x_start) / hx + 0.5);

    for (j = 0; j < SCREENH; ++j)
        for (i = 0; i < SCREENW; ++i)
            screen[i][j] = (j == yz && i == xz) ? '+' : (j == yz) ? '-' : (i == xz) ? '|' : ' ';

    for (i = 0; i < SCREENW; ++i)
        if (valid[i] == 1)
        {
            j = (int)floor((ymax - y[i]) / hy + 0.5);
            if (j >= 0 && j < SCREENH) screen[i][j] = '*';
        }

    printf("\n");
    for (j = 0; j < SCREENH; ++j)
    {
        for (i = 0; i < SCREENW; ++i) putchar(screen[i][j]);
        putchar('\n');
    }
    printf("\n");
}
