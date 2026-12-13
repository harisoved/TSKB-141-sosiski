#include <stdio.h>
#include <math.h>
#include <stdbool.h>

/* Указан интервал [0.1; 0.8], но на нём ряд расходится,
   поэтому взят интервал [-0.8; -0.1] */
const double A = -0.8;
const double B = -0.1;
const double H = 0.1;
const double EPS = 1.0 / (40.0 * 40.0 * 40.0 * 40.0 * 40.0);

/**
 * @brief Вычисляет значение функции ln(1 / (2 + 2x + x^2))
 * @param x значение аргумента
 * @return значение функции
 */
double getY(const double x);

/**
 * @brief Проверяет, сходится ли ряд в точке x (условие |t| < 1, t = (1 + x)^2)
 * @param x значение аргумента
 * @return true, если ряд сходится, иначе false
 */
bool isConvergent(const double x);

/**
 * @brief Вычисляет сумму ряда S = Σ (-1)^n (1 + x)^(2n) / n с точностью e
 * @param x значение аргумента, при котором ряд сходится
 * @param e точность вычисления: суммирование идёт, пока |a| >= e
 * @return значение суммы
 */
double getSum(const double x, const double e);

/**
 * @brief Вычисляет коэффициент рекуррентной формулы a(n+1) / a(n)
 * @param t значение (1 + x)^2
 * @param n номер текущего члена ряда, n >= 1
 * @return значение коэффициента -t * n / (n + 1)
 */
double getCoef(const double t, const int n);

/**
 * @brief Точка входа в программу
 * @return 0 при успешном выполнении
 */
int main()
{
    printf("%10s %15s %15s\n", "x", "y", "S");
    for (double x = A; x < B + H / 2; x += H)
    {
        if (isConvergent(x))
        {
            printf("%10.2lf %15.8lf %15.8lf\n", x, getY(x), getSum(x, EPS));
        }
        else
        {
            printf("%10.2lf %15.8lf %15s\n", x, getY(x), "diverges");
        }
    }
    return 0;
}

double getY(const double x)
{
    return log(1.0 / (2 + 2 * x + x * x));
}

bool isConvergent(const double x)
{
    return fabs(1 + x) < 1;
}

double getSum(const double x, const double e)
{
    double t = (1 + x) * (1 + x);
    double a = -t;
    double result = 0;
    for (int n = 1; fabs(a) >= e; n++)
    {
        result += a;
        a *= getCoef(t, n);
    }
    return result;
}

double getCoef(const double t, const int n)
{
    return -t * n / (n + 1);
}
