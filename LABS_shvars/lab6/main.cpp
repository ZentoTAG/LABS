#include <cmath>
#include <iomanip>
#include <iostream>

// Вариант 26:
// y'' - (x / 2)y' + 0.5y = 2x,
// 0.4y(0.2) - y'(0.2) = 1.5,
// y'(0.5) = 0.4.
// Шаг сетки h = 0.05.

int main() {
    constexpr int n = 6;          // число отрезков сетки
    constexpr double left = 0.2;
    constexpr double h = 0.05;

    // p и q — прогоночные коэффициенты, y — искомые значения.
    // Другие одномерные массивы не используются.
    double p[n];
    double q[n];
    double y[n + 1];

    const double alpha0 = 0.4;
    const double alpha1 = -1.0;
    const double A = 1.5;
    const double beta0 = 0.0;
    const double beta1 = 1.0;
    const double B = 0.4;

    // Левое краевое условие:
    // (alpha0 - alpha1 / h)y0 + alpha1 / h y1 = A.
    const double leftDenominator = alpha0 * h - alpha1;
    p[0] = -alpha1 / leftDenominator;
    q[0] = A * h / leftDenominator;

    // Прямой ход прогонки для внутренних узлов i = 1,...,n-1.
    for (int i = 1; i < n; ++i) {
        const double x = left + i * h;
        const double coefficientP = -x / 2.0;
        const double coefficientQ = 0.5;
        const double rightPart = 2.0 * x;

        // a_i y_(i-1) - b_i y_i + y_(i+1) = d_i.
        const double denominator = 1.0 + 0.5 * coefficientP * h;
        const double a = (1.0 - 0.5 * coefficientP * h) / denominator;
        const double b = (2.0 - coefficientQ * h * h) / denominator;
        const double d = h * h * rightPart / denominator;

        const double sweepDenominator = a * p[i - 1] - b;
        p[i] = -1.0 / sweepDenominator;
        q[i] = (d - a * q[i - 1]) / sweepDenominator;
    }

    // Правое краевое условие: beta0*y_n + beta1*y'_n = B.
    // y'_n приближённо заменяется разностью (y_n - y_(n-1)) / h.
    y[n] = (B * h + beta1 * q[n - 1]) /
           (beta0 * h + beta1 * (1.0 - p[n - 1]));

    // Обратный ход прогонки.
    for (int i = n - 1; i >= 0; --i) {
        y[i] = p[i] * y[i + 1] + q[i];
    }

    std::cout << std::fixed << std::setprecision(10);
    std::cout << "Метод прогонки, вариант 26\n";
    std::cout << "h = " << h << "\n\n";
    std::cout << "       x                 y(x)\n";
    std::cout << "------------------------------------\n";
    for (int i = 0; i <= n; ++i) {
        std::cout << std::setw(10) << left + i * h
                  << std::setw(20) << y[i] << '\n';
    }

    return 0;
}
