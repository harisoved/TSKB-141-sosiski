#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/**
 * @brief Считывает с клавиатуры значение с плавающей точкой
 * @param message сообщение-приглашение для пользователя
 * @return Считанное значение
 */
double getValue(const char* message);

/**
 * @brief Проверяет, что порог e положителен
 * @param e пороговое значение модуля члена ряда
 */
void checkEpsilon(const double e);

/**
 * @brief Вычисляет сумму всех членов ряда, по модулю не меньших e
 * @param e пороговое значение модуля члена ряда
 * @return Значение суммы
 */
double sumE(const double e);

/**
 * @brief Возвращает множитель рекуррентного перехода от члена k-1 к члену k
 * @param k номер члена ряда, k >= 1
 * @return Коэффициент -1 / ((2k-1) * 2k)
 */
double getCoef(const int k);

/**
 * @brief Точка входа в программу
 * @return 0, если программа выполнена корректно, иначе не 0
 */
int main()
{
    double e = getValue("Enter e: ");
    checkEpsilon(e);
    printf("Sum of elements with |a| >= %lf is: %lf\n", e, sumE(e));
    return 0;
}

double getValue(const char* message)
{
    if (message != NULL)
    {
        printf("%s\n", message);
    }
    double value = 0;
    if (scanf("%lf", &value) != 1)
    {
        printf("Input error\n");
        exit(1);
    }
    return value;
}

void checkEpsilon(const double e)
{
    if (e <= 0)
    {
        printf("Error, e must be positive\n");
        exit(1);
    }
}

double sumE(const double e)
{
    double a = 1.0;
    double result = 0.0;
    for (int k = 1; fabs(a) >= e; k++)
    {
        result += a;
        a *= getCoef(k);
    }
    return result;
}

double getCoef(const int k)
{
    return -1.0 / ((2.0 * k - 1) * (2.0 * k));
}
