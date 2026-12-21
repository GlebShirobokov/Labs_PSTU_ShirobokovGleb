#include <iostream>
#include <cmath>
using namespace std;

double f(double x) {
    return x - 2.0 + sin(1.0 / x);
}

double df(double x) {
    return 1.0 - cos(1.0 / x) / (x * x);
}

int main() {
    double a = 1, b = 2;
    double x0 = (a+b)/2, x1 = x0 - f(x0)/df(x0);
    double eps = 1e-6;
    cout << "x0 = "<< x0 << " x1 = " << x1 << endl;
    while (abs(x0-x1) > eps) {
        x0 = x1 - f(x1)/df(x1);
        x1 = x0 - f(x0)/df(x0);
        cout << "x0 = "<< x0 << " x1 = " << x1 << endl;
    }

    cout << endl << x1 << endl;

    return 0;
}