#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <float.h>
const double F_UNDEF = DBL_MAX;
double f(double x);
double factorial(int n);
double search_root(double a, double b, double epsilon, double y, int* error_code);
double derivative(double x, int* error_code);
int find_extremums_simple(double a, double b, double step,
    double* min_x, double* min_val,
    double* max_x, double* max_val);

int main() {
    setlocale(LC_ALL, "RUS");
    int c;

    do {
        printf("\nВыберите операцию (1 - вычисление f(x), 2 - таблица, 3 - поиск корней, 4 - производная, 5 - экстремумы, 0 - выход): ");
        scanf("%d", &c);

        switch (c) {
        case 1: {
            double x;
            printf("\nВведите x для вычисления функции f(x): ");
            scanf("%lf", &x);
            double res = f(x);
            if (res == F_UNDEF) {
                printf("f(x) не найден\n");
            }
            else {
                printf("f(%.5lf) = %.5lf\n", x, res);
            }
            break;
        }
        case 2: {
            double x, y, s;
            printf("Введите начало интервала: ");
            scanf("%lf", &x);
            printf("Введите шаг: ");
            scanf("%lf", &s);
            printf("Введите конец интервала: ");
            scanf("%lf", &y);
            printf("|      x     |    f(x)    |\n");

            if (s == 0 || ((x < y) && s < 0) || ((x > y) && s > 0)) {
                printf("Шаг выбран неправильно\n");
            }
            else {
                for (double i = x; (s > 0 ? i <= y : i >= y); i += s) {
                    double func_value = f(i);
                    printf("| %10.3lf | %10.3lf |\n", i, func_value);
                }
            }
            break;
        }
        case 3: {
            double a, b, y, epsilon;
            printf("Введите начало и конец интервала: ");
            scanf("%lf %lf", &a, &b);
            printf("Введите y: ");
            scanf("%lf", &y);
            printf("Введите точность поиска значения: ");
            scanf("%lf", &epsilon);

            int error_code = 0;
            double root = search_root(a, b, epsilon, y, &error_code);

            if (error_code != 0) {
                switch (error_code) {
                case 1: printf("Ошибка: точность не должна быть отрицательной.\n"); break;
                case 2: printf("Ошибка: начало и конец интервала не могут совпадать.\n"); break;
                case 3: printf("Ошибка: на заданном интервале нет корня.\n"); break;
                default: printf("Корень не найден.\n"); break;
                }
            }
            else {
                printf("При y равном %lf, значение x будет примерно равно %lf, при точности %lf\n", y, root, epsilon);
            }
            break;
        }
        case 4: {
            double x;
            printf("Введите x для вычисления производной: ");
            scanf("%lf", &x);

            int error_code = 0;
            double df = derivative(x, &error_code);

            if (error_code != 0) {
                printf("Ошибка вычисления производной.\n");
            }
            else {
                printf("f'(%.6f) = %.10f\n", x, df);
            }
            break;
        }
        case 5: {
            double a, b, step;
            printf("Введите начало интервала: ");
            scanf("%lf", &a);
            printf("Введите конец интервала: ");
            scanf("%lf", &b);
            printf("Введите шаг для поиска (рекомендуется 0.01-0.1): ");
            scanf("%lf", &step);

            if (a >= b) {
                printf("Ошибка: начало должно быть меньше конца\n");
                break;
            }
            if (step <= 0) {
                printf("Ошибка: шаг должен быть положительным\n");
                break;
            }

            double min_x, min_val, max_x, max_val;

            int result = find_extremums_simple(a, b, step,
                &min_x, &min_val,
                &max_x, &max_val);

            printf("\n=== Результаты поиска экстремумов ===\n");
            printf("Шаг сканирования: %.6f\n", step);

            if (min_val != F_UNDEF && max_val != F_UNDEF) {
                printf("\nМинимум: f(%.6f) = %.6f\n", min_x, min_val);
                printf("Максимум: f(%.6f) = %.6f\n", max_x, max_val);

                int deriv_error1 = 0, deriv_error2 = 0;
                double deriv_at_min = derivative(min_x, &deriv_error1);
                double deriv_at_max = derivative(max_x, &deriv_error2);

                if (deriv_error1 == 0) {
                    printf("Производная в минимуме: %.6f\n", deriv_at_min);
                }
                if (deriv_error2 == 0) {
                    printf("Производная в максимуме: %.6f\n", deriv_at_max);
                }
            }
            else {
                printf("Не удалось найти экстремумы на заданном интервале.\n");
                printf("Возможно, функция не определена на всём интервале.\n");
            }
            printf("====================================\n");
            break;
        }
        case 0: {
            printf("Выход.\n");
            break;
        }
        default: {
            printf("Такой операции нет\n");
            break;
        }
        }
    } while (c != 0);

    return 0;
}

double factorial(int n) {
    double result = 1;
    if (n < 0) {
        return -1;
    }
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

double f(double x) {
    double y;
    if (x < -2) {
        y = x / sqrt(1 + pow(x, 2));
    }
    else if (x >= -2 && x < 0) {
        if (x == 1 || x == 2) {
            return F_UNDEF;
        }
        y = (x + 1) / ((x - 1) * (x - 2));
    }
    else if (x >= 0) {
        double sum = 0;
        for (int n = 0; n <= 5; n++) {
            double num = pow(-x, n);
            double denominator = factorial(n);
            if (denominator == -1) {
                return F_UNDEF;
            }
            sum += num / denominator;
        }
        y = sum;
    }
    return y;
}

double search_root(double a, double b, double epsilon, double y, int* error_code) {
    *error_code = 0;

    if (epsilon <= 0) {
        *error_code = 1;
        return 0;
    }

    if (a == b) {
        *error_code = 2;
        return 0;
    }

    double fa = f(a) - y;
    double fb = f(b) - y;

    if (fa == F_UNDEF || fb == F_UNDEF) {
        *error_code = 4;
        return 0;
    }

    if (fa * fb > 0) {
        *error_code = 3;
        return 0;
    }

    double c;
    while (fabs(b - a) > epsilon) {
        c = (a + b) / 2;
        double fc = f(c) - y;

        if (fc == F_UNDEF) {
            *error_code = 4;
            return 0;
        }

        if (fa * fc <= 0) {
            b = c;
            fb = fc;
        }
        else {
            a = c;
            fa = fc;
        }
    }
    double x = (a + b) / 2;
    return x;
}

double derivative(double x, int* error_code) {
    *error_code = 0;
    const double h = 1e-5;
    double f1 = f(x + h);
    double f2 = f(x - h);

    if (f1 == F_UNDEF || f2 == F_UNDEF) {
        *error_code = 1;
        return F_UNDEF;
    }

    return (f1 - f2) / (2.0 * h);
}

int find_extremums_simple(double a, double b, double step,
    double* min_x, double* min_val,
    double* max_x, double* max_val) {

    if (a >= b || step <= 0) {
        return 1;
    }

    *min_x = a;
    *max_x = a;
    *min_val = f(a);
    *max_val = f(a);

    if (*min_val == F_UNDEF) {
        *min_val = F_UNDEF;
        *max_val = F_UNDEF;
        return 2;
    }

    double fb = f(b);
    if (fb != F_UNDEF) {
        if (fb < *min_val) {
            *min_x = b;
            *min_val = fb;
        }
        if (fb > *max_val) {
            *max_x = b;
            *max_val = fb;
        }
    }

    for (double x = a + step; x < b; x += step) {
        double fx = f(x);

        if (fx == F_UNDEF) {
            continue;
        }

        if (fx < *min_val) {
            *min_x = x;
            *min_val = fx;
        }

        if (fx > *max_val) {
            *max_x = x;
            *max_val = fx;
        }
    }

    return 0;
}