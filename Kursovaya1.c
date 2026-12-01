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
void print_table(TFun f, double x_start, double x_end, double step);
void plot_func(TFun f, double x_start, double x_end);
double* tabl_func(TFun func, double xmin, double xmax, double dx, int* size);
double* sort_func(double* x, int size, char c);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");

    TFun funcs[2] = { Y, V };
    int menu = -1;
    int choice, range_mode;
    double x, x_start, x_end, step, res;
    TFun f = NULL;
    double* arr = NULL;
    int size, i;
    char sort_dir;

    printf("--- Вариант 27. Селиванов Эрик Микаелевич ---\n\n");

    while (menu != 0)
    {
        printf("\n-------------------------\n");
        printf("1. Значение функции в точке\n");
        printf("2. Таблица значений на промежутке\n");
        printf("3. Построение графика функции\n");
        printf("4. Подзадача 2 (массив значений и сортировка)\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");

        if (scanf("%d", &menu) != 1)
        {
            printf("Ошибка ввода!\n");
            while (getchar() != '\n');
            menu = -1;
            continue;
        }

        if (menu == 0)
        {
            break;
        }

        if (menu < 1 || menu > 4)
        {
            printf("Ошибка: выберите пункт от 0 до 4!\n");
            continue;
        }

        printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
        if (scanf("%d", &choice) != 1 || choice < 1 || choice > 2)
        {
            printf("Ошибка: нужно выбрать 1 или 2!\n");
            while (getchar() != '\n');
            continue;
        }

        f = funcs[choice - 1];

        if (menu >= 2 && menu <= 4)
        {
            printf("Выберите промежуток (1 - стандартный [-5; 5], 2 - ввести вручную): ");
            if (scanf("%d", &range_mode) != 1)
            {
                printf("Ошибка ввода!\n");
                while (getchar() != '\n');
                continue;
            }

            switch (range_mode)
            {
                case 1:
                    x_start = -5.0;
                    x_end = 5.0;
                    break;
                case 2:
                    printf("Введите X_start и X_end: ");
                    if (scanf("%lf %lf", &x_start, &x_end) != 2 || x_start >= x_end)
                    {
                        printf("Ошибка: X_start должно быть меньше X_end!\n");
                        while (getchar() != '\n');
                        continue;
                    }
                    break;
                default:
                    printf("Ошибка выбора промежутка!\n");
                    continue;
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

                if (check_odz(f, x) == 0)
                {
                    printf("| %8.3lf |    Ошибка ОДЗ |\n", x);
                }
                else
                {
                    res = f(x);
                    printf("| %8.3lf | %11.4lf |\n", x, res);
                }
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
                printf("Введите шаг dx: ");
                if (scanf("%lf", &step) != 1 || step <= 0.0)
                {
                    printf("Ошибка: шаг должен быть больше 0!\n");
                    while (getchar() != '\n');
                    continue;
                }

                size = 0;
                arr = tabl_func(f, x_start, x_end, step, &size);
                if (arr == NULL || size == 0)
                {
                    printf("Нет допустимых значений на данном интервале!\n");
                    if (arr != NULL)
                    {
                        free(arr);
                    }
                    continue;
                }

                printf("\nИсходный массив значений (%d элементов):\n", size);
                for (i = 0; i < size; i++)
                {
                    printf("%.4lf ", arr[i]);
                }
                printf("\n");

                printf("Выберите направление сортировки ('a' - по возрастанию, 'd' - по убыванию): ");
                scanf(" %c", &sort_dir);
                while (getchar() != '\n');

                if (sort_dir != 'a' && sort_dir != 'd')
                {
                    printf("Ошибка: неверный параметр сортировки!\n");
                    free(arr);
                    continue;
                }

                arr = sort_func(arr, size, sort_dir);

                printf("\nОтсортированный массив:\n");
                for (i = 0; i < size; i++)
                {
                    printf("%.4lf ", arr[i]);
                }
                printf("\n");

                free(arr);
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
    {
        return (sin(3.0 * x) + x * x) / pow(1.0 + x * x, 1.0 / 3.0);
    }
    else if (x <= 3.0)
    {
        return sqrt(x * x + 4.0);
    }
    else
    {
        return fabs(x - exp(-4.0));
    }
}

int check_odz(TFun f, double x)
{
    if (f == Y)
    {
        if (fabs(x) < 1e-9 || fabs(cos(1.0 / x)) < 1e-9 || x > 700.0)
        {
            return 0;
        }
    }
    return 1;
}

void print_table(TFun f, double x_start, double x_end, double step)
{
    double x, res;
    printf("\n-------------------------\n");
    printf("|    X     |   Результат |\n");
    printf("-------------------------\n");

    for (x = x_start; x <= x_end + 1e-12; x += step)
    {
        if (check_odz(f, x) == 0)
        {
            printf("| %8.3lf |    Ошибка ОДЗ |\n", x);
        }
        else
        {
            res = f(x);
            printf("| %8.3lf | %11.4lf |\n", x, res);
        }
    }
    printf("-------------------------\n\n");
}

void plot_func(TFun f, double x_start, double x_end)
{
    char screen[SCREENW][SCREENH];
    double y[SCREENW];
    int valid[SCREENW];
    double ymin = 0.0, ymax = 0.0;
    int has_val = 0;
    double hx = (x_end - x_start) / (SCREENW - 1);
    double hy, x;
    int i, j, xz, yz;

    for (i = 0; i < SCREENW; ++i)
    {
        x = x_start + i * hx;
        valid[i] = check_odz(f, x);
        if (valid[i] == 1)
        {
            y[i] = f(x);
            if (has_val == 0)
            {
                ymin = y[i];
                ymax = y[i];
                has_val = 1;
            }
            else
            {
                if (y[i] < ymin) ymin = y[i];
                if (y[i] > ymax) ymax = y[i];
            }
        }
    }

    if (has_val == 0)
    {
        printf("Нет допустимых точек для построения графика!\n");
        return;
    }

    if (fabs(ymax - ymin) < 1e-9)
    {
        ymax = ymin + 1.0;
    }

    hy = (ymax - ymin) / (SCREENH - 1);
    yz = (int)floor(ymax / hy + 0.5);
    xz = (int)floor((0.0 - x_start) / hx + 0.5);

    for (j = 0; j < SCREENH; ++j)
    {
        for (i = 0; i < SCREENW; ++i)
        {
            if (j == yz && i == xz) screen[i][j] = '+';
            else if (j == yz) screen[i][j] = '-';
            else if (i == xz) screen[i][j] = '|';
            else screen[i][j] = ' ';
        }
    }

    for (i = 0; i < SCREENW; ++i)
    {
        if (valid[i] == 1)
        {
            j = (int)floor((ymax - y[i]) / hy + 0.5);
            if (j >= 0 && j < SCREENH)
            {
                screen[i][j] = '*';
            }
        }
    }

    printf("\n");
    for (j = 0; j < SCREENH; ++j)
    {
        for (i = 0; i < SCREENW; ++i)
        {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
    printf("\n");
}

double* tabl_func(TFun func, double xmin, double xmax, double dx, int* size)
{
    int max_count = (int)floor((xmax - xmin) / dx) + 2;
    double* arr = (double*)malloc(max_count * sizeof(double));
    int k = 0;
    double x;

    if (arr == NULL)
    {
        *size = 0;
        return NULL;
    }

    for (x = xmin; x <= xmax + 1e-12; x += dx)
    {
        if (check_odz(func, x) == 1)
        {
            arr[k] = func(x);
            k++;
        }
    }

    *size = k;
    return arr;
}

double* sort_func(double* x, int size, char c)
{
    int i, j;
    double tmp;

    for (i = 0; i < size - 1; i++)
    {
        for (j = 0; j < size - i - 1; j++)
        {
            if ((c == 'a' && x[j] > x[j + 1]) || (c == 'd' && x[j] < x[j + 1]))
            {
                tmp = x[j];
                x[j] = x[j + 1];
                x[j + 1] = tmp;
            }
        }
    }
    return x;
}
