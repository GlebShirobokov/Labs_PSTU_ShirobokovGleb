#include<iostream>
#include<cmath>

using namespace std;

double func(double x){
    return x - 2 + sin(1/x);
}

double polov(double a, double b){
    return (a+b)/2;
}

int main(){
    double a = 1, b = 2;
    double e = 0.000001;
    double x0 = polov(a, b);
    
    while(e < abs(a - b)){
    if(func(a) * func(x0) < 0){
        b = x0;
    }
    else{
        a = x0;
    }
    x0 = polov(a, b);
    cout << "x0 = "<< a << " x1 = " << b << endl;
}
cout << b;
return 0;
}