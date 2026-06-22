#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

double f(double x) {
    return 2.0 * log10(x + 7.0) - 5.0 * sin(x);
}

double bisection(double a, double b, double eps) {
    while (b - a > eps) {
        double c = (a + b) / 2.0;
        if (f(a) * f(c) <= 0)
            b = c;
        else
            a = c;
    }
    return (a + b) / 2.0;
}

double secant(double x0, double x1, double eps) {
    for (int i = 0; i < 100; i++) {
        double fx0 = f(x0);
        double fx1 = f(x1);

        if (fabs(fx1) < eps)
            return x1;

        double x2 = x1 - fx1 * (x1 - x0) / (fx1 - fx0);

        if (fabs(x2 - x1) < eps)
            return x2;

        x0 = x1;
        x1 = x2;
    }
    return x1;
}

int main() {
    setlocale(LC_ALL, "Russian");

    const double eps = 0.01;

    double intervals[][2] = {
        {-6.4, -6.3},
        {-3.4, -3.3},
        {0.3, 0.4},
        {2.7, 2.8},
        {6.7, 6.8}
    };

    cout << "Уравнение: 2*lg(x+7) = 5*sin(x)" << endl;
    cout << "Точность: " << eps << endl << endl;

    cout << fixed << setprecision(4);

    for (int i = 0; i < 5; i++) {
        double a = intervals[i][0];
        double b = intervals[i][1];

        double rootB = bisection(a, b, eps);
        double rootS = secant(a, b, eps);

        cout << "Корень на [" << a << "; " << b << "]:" << endl;
        cout << "  Бисекция:  x = " << rootB << ", f(x) = " << f(rootB) << endl;
        cout << "  Секущие:   x = " << rootS << ", f(x) = " << f(rootS) << endl;
        cout << endl;
    }

    return 0;
}
