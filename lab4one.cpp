#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <tuple>

using namespace std;

const double EPS = 1e-4;

// f(x) = cos(x+0.3) - x^2
double f(double x) {
    return cos(x + 0.3) - x * x;
}

// f'(x) = -sin(x+0.3) - 2x
double df(double x) {
    return -sin(x + 0.3) - 2 * x;
}

// phi для положительного корня: x = sqrt(cos(x+0.3))
double phi_positive(double x) {
    double val = cos(x + 0.3);
    if (val < 0) return 0.5;
    return sqrt(val);
}

// phi для отрицательного корня: x = -sqrt(cos(x+0.3))
double phi_negative(double x) {
    double val = cos(x + 0.3);
    if (val < 0) return -0.5;
    return -sqrt(val);
}

// Метод половинного деления
void bisection(double a, double b, const string& root_name) {
    cout << "\n=== Метод половинного деления (" << root_name << ") ===\n";
    
    if (f(a) * f(b) >= 0) {
        cout << "Корень не отделён на [" << a << ", " << b << "]\n";
        return;
    }
    
    vector<tuple<int, double, double, double>> table;
    int n = 0;
    
    while ((b - a) > EPS) {
        table.emplace_back(n, a, b, b - a);
        double c = (a + b) / 2;
        if (f(a) * f(c) < 0)
            b = c;
        else
            a = c;
        n++;
    }
    
    double root = (a + b) / 2;
    
    cout << "N\ta_n\t\tb_n\t\tb_n - a_n\n";
    for (const auto& [n, a_val, b_val, diff] : table) {
        cout << n << "\t" << fixed << setprecision(6) << a_val << "\t" << b_val << "\t" << diff << endl;
    }
    cout << "Приближённый корень: " << root << endl;
    cout << "Проверка f(корень) = " << scientific << f(root) << endl;
}

// Метод Ньютона
void newton(double x0, const string& root_name) {
    cout << "\n=== Метод Ньютона (" << root_name << ") ===\n";
    
    vector<tuple<int, double, double, double>> table;
    double x = x0;
    int n = 0;
    double diff;
    
    do {
        double fx = f(x);
        double dfx = df(x);
        if (fabs(dfx) < 1e-12) {
            cout << "Производная близка к нулю\n";
            return;
        }
        double x_next = x - fx / dfx;
        diff = fabs(x_next - x);
        table.emplace_back(n, x, x_next, diff);
        x = x_next;
        n++;
    } while (diff > EPS && n < 100);
    
    cout << "N\tx_n\t\tx_{n+1}\t\t|x_{n+1} - x_n|\n";
    for (const auto& [n, xn, xnp1, diff] : table) {
        cout << n << "\t" << fixed << setprecision(6) << xn << "\t" << xnp1 << "\t" << diff << endl;
    }
    cout << "Корень: " << x << endl;
    cout << "Проверка f(корень) = " << scientific << f(x) << endl;
}

// Метод простых итераций (положительный корень)
void fixedPoint_positive() {
    cout << "\n=== Метод простых итераций (положительный корень) ===\n";
    double x = 0.5;
    vector<tuple<int, double, double, double>> table;
    int n = 0;
    double diff;
    
    do {
        double x_next = phi_positive(x);
        if (isnan(x_next)) {
            cout << "Ошибка: NaN\n";
            return;
        }
        diff = fabs(x_next - x);
        table.emplace_back(n, x, x_next, diff);
        x = x_next;
        n++;
    } while (diff > EPS && n < 100);
    
    cout << "N\tx_n\t\tx_{n+1}\t\t|x_{n+1} - x_n|\n";
    for (const auto& [n, xn, xnp1, diff] : table) {
        cout << n << "\t" << fixed << setprecision(6) << xn << "\t" << xnp1 << "\t" << diff << endl;
    }
    cout << "Корень: " << x << endl;
    cout << "Проверка f(корень) = " << scientific << f(x) << endl;
}

// Метод простых итераций (отрицательный корень)
void fixedPoint_negative() {
    cout << "\n=== Метод простых итераций (отрицательный корень) ===\n";
    double x = -0.5;
    vector<tuple<int, double, double, double>> table;
    int n = 0;
    double diff;
    
    do {
        double x_next = phi_negative(x);
        if (isnan(x_next)) {
            cout << "Ошибка: NaN\n";
            return;
        }
        diff = fabs(x_next - x);
        table.emplace_back(n, x, x_next, diff);
        x = x_next;
        n++;
    } while (diff > EPS && n < 100);
    
    cout << "N\tx_n\t\tx_{n+1}\t\t|x_{n+1} - x_n|\n";
    for (const auto& [n, xn, xnp1, diff] : table) {
        cout << n << "\t" << fixed << setprecision(6) << xn << "\t" << xnp1 << "\t" << diff << endl;
    }
    cout << "Корень: " << x << endl;
    cout << "Проверка f(корень) = " << scientific << f(x) << endl;
}

int main() {
    cout << "==========================================================" << endl;
    cout << "Решение уравнения cos(x+0.3) = x^2" << endl;
    cout << "Точность: eps = 1e-4" << endl;
    cout << "==========================================================" << endl;
    
    // Положительный корень на [0, 1]
    cout << "\n========== ПОЛОЖИТЕЛЬНЫЙ КОРЕНЬ ==========" << endl;
    bisection(0.0, 1.0, "положительный корень");
    newton(0.5, "положительный корень");
    fixedPoint_positive();
    
    // Отрицательный корень на [-1, -0.5]
    cout << "\n========== ОТРИЦАТЕЛЬНЫЙ КОРЕНЬ ==========" << endl;
    bisection(-1.0, -0.5, "отрицательный корень");
    newton(-0.5, "отрицательный корень");
    fixedPoint_negative();
    
    cout << "\n==========================================================" << endl;
    cout << "Программа завершена." << endl;
    cout << "==========================================================" << endl;
    
    return 0;
}
