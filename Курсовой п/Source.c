#include <stdio.h>
#include <math.h>
#include <locale.h>

double Y(double x)
{
    return log(x) + sqrt(x) - 1.0 / (x + 1);
}

double V(double x)
{
    if (x <= -1)
        return cos(x) / (1 + x * x);
    else if (x < 1)
        return x * x - 0.5;
    else
        return log(x) - 1.0 / (x + 1);
}

double value(int choice, double x)
{
    if (choice == 1)
        return Y(x);
    else
        return V(x);
}

int odz(int choice, double x)
{
    if (choice == 1 && x <= 0)
        return 0;
    else
        return 1;
}

int interval(double a, double b, double h)
{
    if (h <= 0 || a > b)
        return 0;
    else if ((b - a) / h >= 1000)
        return 0;
    else
        return 1;
}

int tabl_func(int choice, double a, double b, double h, double x[], double y[])
{
    int i, n = 0;
    int steps = (int)((b - a) / h + 0.000000001);
    for (i = 0; i <= steps && i < 1000; i++)
    {
        x[n] = a + i * h;
        if (odz(choice, x[n]))
        {
            y[n] = value(choice, x[n]);
            n++;
        }
    }
    return n;
}

int table(double x[], double y[], int n)
{
    int i;
    printf("%14s | %14s\n", "x", "f(x)");
    for (i = 0; i < n; i++)
        printf("%14.8g | %14.8g\n", x[i], y[i]);
    return n;
}

int sort_func(double x[], double y[], int n, int order)
{
    int i, j, swaps = 0;
    double t;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if ((order == 1 && y[j] > y[j + 1]) ||
                (order == 2 && y[j] < y[j + 1]))
            {
                t = y[j];
                y[j] = y[j + 1];
                y[j + 1] = t;
                t = x[j];
                x[j] = x[j + 1];
                x[j + 1] = t;
                swaps++;
            }
    return swaps;
}

int graph(double x[], double y[], int n)
{
    int i, j, pos, zero;
    double low = 0, high = 0;
    for (i = 0; i < n; i++)
    {
        if (y[i] < low)
            low = y[i];
        if (y[i] > high)
            high = y[i];
    }
    if (low == high)
        high = 1;
    zero = (int)round(-low * 50 / (high - low));
    printf("           x   f(x) ->  [%g, %g]\n", low, high);
    for (i = 0; i < n; i++)
    {
        printf("%12.6g   ", x[i]);
        pos = (int)round((y[i] - low) * 50 / (high - low));
        for (j = 0; j <= 50; j++)
        {
            if (j == pos)
                printf("*");
            else if (j == zero)
                printf("|");
            else
                printf(" ");
        }
        printf("\n");
    }
    return n;
}

int main()
{
    int action, choice, order, n;
    double a, b, h, point, x[1000], y[1000];
    setlocale(LC_CTYPE, "Rus");
    while (1)
    {
        printf("\n1. Значение в точке\n2. Таблица\n3. График\n4. Сортировка\n0. Выход\n");
        scanf("%d", &action);
        if (action == 0)
            return 0;
        printf("1. Y(x)\n2. V(x)\n");
        scanf("%d", &choice);
        if (choice != 1 && choice != 2)
            continue;
        switch (action)
        {
        case 1:
            printf("x = ");
            scanf("%lf", &point);
            if (odz(choice, point))
                printf("f(x) = %.8g\n", value(choice, point));
            else
                printf("Y определена только при x > 0\n");
            break;
        case 2:
        case 3:
        case 4:
            printf("Начало, конец и шаг через пробел: ");
            scanf("%lf%lf%lf", &a, &b, &h);
            if (!interval(a, b, h))
            {
                printf("Нужно a <= b, h > 0 и не более 1000 точек\n");
                break;
            }
            n = tabl_func(choice, a, b, h, x, y);
            if (n == 0)
                printf("Нет точек из ОДЗ\n");
            else if (action == 3)
                graph(x, y, n);
            else
            {
                if (action == 4)
                {
                    printf("1. По возрастанию f(x)\n2. По убыванию f(x)\n");
                    scanf("%d", &order);
                    sort_func(x, y, n, order);
                }
                table(x, y, n);
            }
            break;
        }
    }
}
