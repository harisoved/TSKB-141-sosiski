#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Считывает с клавиатуры целое число
 * @param message сообщение-приглашение для пользователя
 * @return Считанное целое число
 */
int getInt(const char* message);

/**
 * @brief Проверяет, что количество членов положительно
 * @param n количество членов ряда
 */
void checkPositive(const int n);

/**
 * @brief Вычисляет сумму первых n членов ряда (k = 0 … n-1)
 * @param n количество членов ряда
 * @return Значение суммы
 */
double sumN(const int n);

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
    int n = getInt("Enter n: ");
    checkPositive(n);
    printf("Sum of first %d members is: %lf\n", n, sumN(n));
    return 0;
}

int getInt(const char* message)
{
    if (message != NULL)
    {
        printf("%s\n", message);
    }
    int value = 0;
    if (scanf("%d", &value) != 1)
    {
        printf("Input error\n");
        exit(1);
    }
    return value;
}

void checkPositive(const int n)
{
    if (n <= 0)
    {
        printf("Error, n must be positive\n");
        exit(1);
    }
}

double sumN(const int n)
{
    double a = 1.0;
    double result = a;
    for (int k = 1; k < n; k++)
    {
        a *= getCoef(k);
        result += a;
    }
    return result;
}

double getCoef(const int k)
{
    return -1.0 / ((2.0 * k - 1) * (2.0 * k));
}
