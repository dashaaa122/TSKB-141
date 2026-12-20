#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/**
 * @brief вычисляет значение функции e^(2x)
 * @param x   значение параметра x
 * @return рассчитанное значение функции
 */
double getY(const double x);

/**
 * @brief безопасный ввод вещественного числа с клавиатуры
 * @return введенное значение
 */
double getDouble()
{
    double value = 0.0;
    if (scanf("%lf", &value) != 1)
    {
        printf("Error input\n");
        exit(1);
    }
    return value;
}

/**
 * @brief вычисляет сумму функционального ряда с заданной точностью
 * @param x   значение параметра x
 * @param e   заданная точность вычислений
 * @return рассчитанная сумма ряда
 */
double getSum(const double x, const double e);

/**
 * @brief вычисляет коэффициент для следующего члена ряда
 * @param x   значение параметра x
 * @param i   номер текущего члена ряда
 * @return рассчитанный коэффициент
 */
double getCoef(const double x, const int i);

/**
 * @brief точка входа в программу
 * @return 0, если программа выполнена корректно, иначе не 0
 */
int main()
{
    /* Интервал и шаг  */
    const double xbegin = 0.1;
    const double xend   = 1.0;
    const double step   = 0.1;
    /* Точность 20^-4 */
    const double e = pow(20.0, -4.0);

    int n = (int)round((xend - xbegin) / step);

    printf("x\t\t y\t\t S\n");
    printf("------------------------------------------\n");

    for (int k = 0; k <= n; k++)
    {
        double x = xbegin + k * step;
        printf("%lf\t %lf\t %lf\n", x, getY(x), getSum(x, e));
    }

    return 0;
}

double getY(const double x)
{
    return exp(2.0 * x);
}

double getSum(const double x, const double e)
{
    double a = 1.0;      /* a_0 = 1 */
    double result = a;   /* S = a_0 */

    int i = 1;
    while (fabs(a) > e)
    {
        a *= getCoef(x, i);   /* a_i = a_{i-1} * 2x / i */
        result += a;
        i++;
    }

    return result;
}

double getCoef(const double x, const int i)
{
    return (2.0 * x) / i;
}
