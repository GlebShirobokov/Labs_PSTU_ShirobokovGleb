#include <iostream>
#include <cmath>
using namespace std;

double phi(double x) {
    return 2.0 - sin(1.0 / x);
}

int main() {
    double a = 1, b = 2;
    double x0 = (a+b)/2, x1 = phi(x0);
    double eps = 1e-6;
    cout << "x0 = "<< x0 << " x1 = " << x1 << endl;
    
    while (abs(x0-x1) > eps) {
        x0 = phi(x1);
        x1 = phi(x0);
        cout << "x0 = "<< x0 << " x1 = " << x1 << endl;
    }
    cout << endl << x1 << endl;

    return 0;
}