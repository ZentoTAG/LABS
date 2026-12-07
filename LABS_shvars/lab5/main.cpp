
#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>

using namespace std;


double f(double x, double y) {
    return x / (3.0 * y);
}

// Решение задачи методом усовершенствованных ломаных
vector<double> solve(double h) {
    double x = 1.0;
    double y = 1.0;

    int n = static_cast<int>(round(1.0 / h));

    vector<double> result;
    result.push_back(y);

    for (int i = 0; i < n; i++) {

        double x_mid = x + h / 2.0;
        double y_mid = y + (h / 2.0) * f(x, y);

        double y_next = y + h * f(x_mid, y_mid);

        x += h;
        y = y_next;

        result.push_back(y);
    }

    return result;
}

int main() {
    double h1 = 0.1;
    double h2 = 0.05;

    vector<double> y1 = solve(h1);
    vector<double> y2 = solve(h2);

    cout << fixed << setprecision(10);

    // Результаты при h = 0.1
    cout << "Результаты при шаге h = 0.1\n";
    cout << "--------------------------------\n";
    cout << "     x          y\n";

    for (int i = 0; i < y1.size(); i++) {
        cout << setw(10) << 1.0 + i * h1
             << setw(16) << y1[i] << '\n';
    }

    // Результаты при h = 0.05
    cout << "\nРезультаты при шаге h = 0.05\n";
    cout << "--------------------------------\n";
    cout << "     x          y\n";

    for (int i = 0; i < y2.size(); i++) {
        cout << setw(10) << 1.0 + i * h2
             << setw(16) << y2[i] << '\n';
    }

    // Оценка погрешности по Рунге с шагом h/2
    int k = 2;

    double error = abs(y2.back() - y1.back())
                   / (pow(2, k) - 1);
                   
    // Уточнённое значение 
    double refined = y2.back()
                     + (y2.back() - y1.back())
                     / (pow(2, k) - 1);

    cout << "\nОценка погрешности по правилу Рунге:\n";
    cout << "--------------------------------\n";
    cout << "Приближенное значение при h = 0.1: "
         << y1.back() << '\n';

    cout << "Приближенное значение при h = 0.05: "
         << y2.back() << '\n';

    cout << "Оценка погрешности: " << error << '\n';
    cout << "Уточненное значение: " << refined << '\n';

    return 0;
}
