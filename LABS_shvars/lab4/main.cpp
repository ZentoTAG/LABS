#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <string>
using namespace std;

const double EPS = 1e-5;
const double A = 0.6, B = 1.8;

// Подынтегральная функция (вариант 26)
double f(double x) { return x * x / sqrt(x * x + 1.7); }

// Первообразная F(x) = x/2*sqrt(x^2+k) - k/2*ln(x+sqrt(x^2+k)), k = 1.7
double F(double x) {
    double k = 1.7, r = sqrt(x * x + k);
    return x / 2 * r - k / 2 * log(x + r);
}

// Формула трапеций с n частями
double trapezoid(int n) {
    double h = (B - A) / n;
    double s = (f(A) + f(B)) / 2;
    for (int i = 1; i < n; i++) s += f(A + i * h);
    return h * s;
}

// Формула Симпсона (n чётное)
double simpson(int n) {
    double h = (B - A) / n;
    double s = f(A) + f(B);
    for (int i = 1; i < n; i++)
        s += (i % 2 == 0 ? 2 : 4) * f(A + i * h);
    return h / 3 * s;
}

// Формула Гаусса с n узлами (n = 4 или 5)
double gauss(int n) {
    vector<double> t, c;
    if (n == 4) {
        t = {-0.8611363116, -0.3399810436, 0.3399810436, 0.8611363116};
        c = {0.3478548451, 0.6521451549, 0.6521451549, 0.3478548451};
    } else {
        t = {-0.9061798459, -0.5384693101, 0.0, 0.5384693101, 0.9061798459};
        c = {0.2369268851, 0.4786286705, 0.5688888889, 0.4786286705, 0.2369268851};
    }
    double s = 0;
    for (int i = 0; i < n; i++) {
        double x = (B + A) / 2 + (B - A) / 2 * t[i];
        s += c[i] * f(x);
    }
    return (B - A) / 2 * s;
}

// Алгоритм: n = 10, удваиваем n, пока |I(2n) - I(n)| > EPS, затем правило Рунге.
// m - порядок формулы (2 для трапеций, 4 для Симпсона)
double run(double (*rule)(int), int m, const char* name) {
    int n = 10;
    double I1 = rule(n), I2, d;
    cout << name << ":\n   n1 |   I(n1)   |   n2 |   I(n2)   | |I(n2)-I(n1)|\n";
    do {
        I2 = rule(2 * n);                 // значение при удвоенном числе частей
        d = fabs(I2 - I1);
        cout << setw(5) << n << " | " << setw(10) << I1 << " | "
             << setw(4) << 2 * n << " | " << setw(10) << I2 << " | "
             << scientific << setprecision(3) << d << fixed << setprecision(8) << endl;
        if (d > EPS) {                    // точность не достигнута: удваиваем n
            n *= 2;
            I1 = I2;
        }
    } while (d > EPS);
    // правило Рунге: I = I2 + n1^m / (n2^m - n1^m) * (I2 - I1)
    double n1 = n, n2 = 2 * n;
    double I = I2 + pow(n1, m) / (pow(n2, m) - pow(n1, m)) * (I2 - I1);
    cout << "Уточнение по Рунге: " << I << endl << endl;
    return I;
}

void show(const string& name, double I, double exact) {
    cout << name << fixed << setprecision(8) << I << "   погрешность "
         << scientific << setprecision(2) << fabs(I - exact) << endl;
}

int main() {
    cout << fixed << setprecision(8);
    double exact = F(B) - F(A);
    cout << "Точное значение (по первообразной): " << exact << endl << endl;

    double It = run(trapezoid, 2, "Формула трапеций");
    double Is = run(simpson, 4, "Формула Симпсона");
    double G4 = gauss(4), G5 = gauss(5);

    cout << "Результаты и погрешности относительно точного значения:\n";
    show("Трапеции + Рунге : ", It, exact);
    show("Симпсон + Рунге  : ", Is, exact);
    show("Гаусс, n = 4     : ", G4, exact);
    show("Гаусс, n = 5     : ", G5, exact);
    return 0;
}
