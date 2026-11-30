#define _CRT_SECURE_NO_WARNINGS
#include <math.h>
#include <stdio.h>

#define N 100

typedef double (*TFun)(double);

static double Y(double x)
{
    return x > 0 ? 1.5 * log(x) : NAN; 
}

static double V(double x)
{
    if (x < 0) return exp(cos(x));
    if (x <= 1) return -2 * x;

    double t = (x - 1) * (x + 1);
    if (!isfinite(t)) return NAN;
    double radicand = tan(t);
    return radicand >= 0 ? sqrt(radicand) : NAN;
}

static double S(double x)
{
    if (x == -1) return NAN;
    double t = (x - 1) / (x + 1);
    double sum = 0;
    for (int k = 1; k <= 7; k += 2)
        sum += pow(t, k) / k;
    return sum;
}

static double arg_min(TFun f, const double x[], int n)
{
    int best = -1;
    double ymin = 0;
    for (int i = 0; i < n; ++i)
    {
        double y = f(x[i]);
        if (!isfinite(y)) continue;
        if (best == -1 || y < ymin)
        {
            ymin = y;
            best = i;
        }
    }
    return best == -1 ? NAN : x[best];
}

int main(void)
{
    TFun functions[] = { S, V, Y };
    const char *names[] = { "S", "V", "Y" };
    int choice, n;
    double x[N];

    puts("Функция: 1 — S(x), 2 — V(x), 3 — Y(x)");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 3)
    {
        puts("Нет такой функции.");
        return 1;
    }

    printf("Количество аргументов (1–%d): ", N);
    if (scanf("%d", &n) != 1 || n < 1 || n > N)
    {
        puts("Недопустимое количество аргументов.");
        return 1;
    }

    printf("Введите %d значений x (дроби через точку): ", n);
    for (int i = 0; i < n; ++i)
    {
        if (scanf("%lf", &x[i]) != 1 || !isfinite(x[i]))
        {
            puts("Ошибка: нужно ввести конечное число.");
            return 1;
        }
    }

    TFun f = functions[choice - 1];
    double xmin = arg_min(f, x, n);
    if (isnan(xmin))
        puts("Функция не определена ни в одной из введённых точек.");
    else
        printf("x_min = %.10g; %s(x_min) = %.10g\n", xmin, names[choice - 1], f(xmin));
    return 0;
}
