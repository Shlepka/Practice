#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

const int N = 3;

void printSystem(double a[N][N + 1]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N + 1; j++)
            cout << setw(10) << a[i][j] << " ";
        cout << endl;
    }
    cout << endl;
}

bool gauss(double a[N][N + 1], double x[N]) {
    for (int k = 0; k < N; k++) {
        int maxRow = k;
        for (int i = k + 1; i < N; i++) {
            if (fabs(a[i][k]) > fabs(a[maxRow][k]))
                maxRow = i;
        }

        if (fabs(a[maxRow][k]) < 1e-12)
            return false;

        for (int j = k; j < N + 1; j++) {
            double temp = a[k][j];
            a[k][j] = a[maxRow][j];
            a[maxRow][j] = temp;
        }

        for (int i = k + 1; i < N; i++) {
            double factor = a[i][k] / a[k][k];
            for (int j = k; j < N + 1; j++)
                a[i][j] -= factor * a[k][j];
        }
    }

    for (int i = N - 1; i >= 0; i--) {
        x[i] = a[i][N];
        for (int j = i + 1; j < N; j++)
            x[i] -= a[i][j] * x[j];
        x[i] /= a[i][i];
    }

    return true;
}

int main() {
    setlocale(LC_ALL, "Russian");

    double a[N][N + 1] = {
        {-9.71,  1.82, -0.73, -6.25},
        { 3.61,  6.25, -2.32, -1.33},
        {-4.64,  1.13,  4.26, -5.00}
    };

    double x[N];

    cout << "Система линейных уравнений (вариант 40):" << endl;
    printSystem(a);

    if (!gauss(a, x)) {
        cout << "Система не имеет единственного решения." << endl;
        return 1;
    }

    cout << fixed << setprecision(4);
    cout << "Решение методом Гаусса:" << endl;
    cout << "x1 = " << x[0] << endl;
    cout << "x2 = " << x[1] << endl;
    cout << "x3 = " << x[2] << endl;

    return 0;
}
