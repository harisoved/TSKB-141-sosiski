#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

/**
 * @brief Считывает с клавиатуры значение с плавающей точкой
 * @param message сообщение-приглашение для пользователя
 * @return Считанное значение
 */
double getValue(const char* message);

/**
 * @brief Проверяет, что шаг табулирования положителен
 * @param step значение шага
 */
void checkStep(const double step);

/**
 * @brief Проверяет, что начало отрезка не превышает конец
 * @param xbegin начало отрезка
 * @param xend конец отрезка
 */
void checkSegment(const double xbegin, const double xend);

/**
 * @brief Проверяет, определена ли функция в точке x
 * @param x аргумент функции
 * @return true, если x > 0 (ln x определён), иначе false
 */
bool isOOF(const double x);

/**
 * @brief Вычисляет значение функции y = 3ln^2(x) + 6ln(x) - 5
 * @param x аргумент функции, должен быть больше 0
 * @return Значение функции в точке x
 */
double getY(const double x);

/**
 * @brief Табулирует функцию на отрезке с заданным шагом
 * @return 0, если программа выполнена корректно, иначе не 0
 */
int main()
{
    double xbegin = getValue("Enter segment start: ");
    double xend = getValue("Enter segment end: ");
    double step = getValue("Enter step: ");
    checkStep(step);
    checkSegment(xbegin, xend);
    for (double x = xbegin; x < xend + step / 2; x += step)
    {
        if (isOOF(x))
        {
            printf("x = %lf, y = %lf\n", x, getY(x));
        }
        else
        {
            printf("x = %lf, y is not defined\n", x);
        }
    }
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

void checkStep(const double step)
{
    if (step <= 0)
    {
        printf("Error, step must be positive\n");
        exit(1);
    }
}

void checkSegment(const double xbegin, const double xend)
{
    if (xbegin > xend)
    {
        printf("Error, segment start must be less than or equal to segment end\n");
        exit(1);
    }
}

bool isOOF(const double x)
{
    return x > 0;
}

double getY(const double x)
{
    return 3 * pow(log(x), 2) + 6 * log(x) - 5;
}
