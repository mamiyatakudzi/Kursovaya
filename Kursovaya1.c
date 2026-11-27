#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

double Y(double x);
double V(double x);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");

    int menu = -1;
    int choice, range_mode;
    double x, x_start, x_end, step;

    printf("=== Вариант 27. Селиванов Эрик Микаелевич ===\n\n");

    while (menu != 0)
    {
        printf("\n-------------------------\n");
        printf("1. Значение функции в точке\n");
        printf("2. Таблица значений на промежутке\n");
        printf("3. Построение графика функции\n");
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

        if (menu < 1 || menu > 3)
        {
            printf("Ошибка: выберите пункт от 0 до 3!\n");
            continue;
        }

        printf("Выберите функцию (1 - Y(x), 2 - V(x)): ");
        if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2))
        {
            printf("ошибка: нужно выбрать 1 или 2!\n");
            while (getchar() != '\n');
            continue;
        }

        if (menu == 1)
        {
            printf("Введите X: ");
            if (scanf("%lf", &x) != 1)
            {
                printf("ошибка ввода числа\n");
                while (getchar() != '\n');
                continue;
            }

            int is_err = 0;
            if (choice == 1)
            {
                if (fabs(x) <= 1e-9 || fabs(cos(1.0 / x)) <= 1e-9)
                {
                    is_err = 1;
                }
            }

            if (is_err == 1)
            {
                printf("| %8.3lf |    ощибка ОДЗ |\n", x);
            }
            else
            {
                double res = (choice == 1) ? Y(x) : V(x);
                if (!isfinite(res))
                    printf("| %8.3lf |    Ошибка ОДЗ |\n", x);
                else
                    printf("| %8.3lf | %11.4lf |\n", x, res);
            }
        }
        else if (menu == 2 || menu == 3)
        {
            printf("Выберите промежуток (1 - стандартный [-5; 5], 2 - ввести вручную): ");
            if (scanf("%d", &range_mode) != 1 || (range_mode != 1 && range_mode != 2))
            {
                printf("ошибка выбора промежутка!\n");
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
                    printf("ошибка:X_start должно быть меньше X_end!\n");
                    while (getchar() != '\n');
                    continue;
                }
            }

            if (menu == 2)
            {
                printf("Введите шаг: ");
                if (scanf("%lf", &step) != 1 || step <= 0.0)
                {
                    printf("Ошибка: шаг должен быть больше 0!\n");
                    while (getchar() != '\n');
                    continue;
                }

                printf("\n-------------------------\n");
                printf("|    X     |   Результат |\n");
                printf("-------------------------\n");

                for (x = x_start; x <= x_end + 1e-12; x += step)
                {
                    int is_err = 0;
                    if (choice == 1)
                    {
                        if (fabs(x) <= 1e-9 || fabs(cos(1.0 / x)) <= 1e-9)
                        {
                            is_err = 1;
                        }
                    }

                    double res = 0.0;
                    if (is_err == 0)
                    {
                        res = (choice == 1) ? Y(x) : V(x);
                        if (!isfinite(res))
                        {
                            is_err = 1;
                        }
                    }

                    switch (is_err)
                    {
                    case 1:
                        printf("| %8.3lf |    Ошибка ОДЗ |\n", x);
                        break;
                    default:
                        printf("| %8.3lf | %11.4lf |\n", x, res);
                        break;
                    }
                }
                printf("-------------------------\n\n");
            }
            else
            {
                double ymin = 0.0, ymax = 0.0;
                int has_val = 0;
                int cols = 60, rows = 20;
                double hx = (x_end - x_start) / (cols - 1);

                for (int i = 0; i < cols; i++)
                {
                    x = x_start + i * hx;
                    if (choice == 1 && (fabs(x) <= 1e-9 || fabs(cos(1.0 / x)) <= 1e-9))
                        continue;

                    double val = (choice == 1) ? Y(x) : V(x);
                    if (!isfinite(val))
                        continue;

                    if (has_val == 0)
                    {
                        ymin = val;
                        ymax = val;
                        has_val = 1;
                    }
                    else
                    {
                        if (val < ymin) ymin = val;
                        if (val > ymax) ymax = val;
                    }
                }

                if (has_val == 0)
                {
                    printf("нет допустимых точек для построения графиеа\n");
                    continue;
                }

                if (fabs(ymax - ymin) < 1e-9)
                {
                    ymax = ymin + 1.0;
                }

                double hy = (ymax - ymin) / (rows - 1);
                int row_zero = (int)floor(ymax / hy + 0.5);
                int col_zero = (int)floor((0.0 - x_start) / hx + 0.5);

                printf("\n");
                for (int r = 0; r < rows; r++)
                {
                    for (int c = 0; c < cols; c++)
                    {
                        x = x_start + c * hx;
                        int ok = 1;
                        double val = 0.0;

                        if (choice == 1 && (fabs(x) <= 1e-9 || fabs(cos(1.0 / x)) <= 1e-9))
                        {
                            ok = 0;
                        }
                        else
                        {
                            val = (choice == 1) ? Y(x) : V(x);
                            if (!isfinite(val)) ok = 0;
                        }

                        int target_r = ok ? (int)floor((ymax - val) / hy + 0.5) : -1;

                        if (ok && target_r == r)
                            printf("*");
                        else if (r == row_zero && c == col_zero)
                            printf("+");
                        else if (r == row_zero)
                            printf("-");
                        else if (c == col_zero)
                            printf("|");
                        else
                            printf(" ");
                    }
                    printf("\n");
                }
                printf("\n");
            }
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
