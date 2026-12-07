#include<iostream>
#include<string>
using namespace std;

struct worker
{
    string fio;
    int days;
    double sal;
    double prem;
    double func(){
        return days*sal+prem;
    }
};


int main(){
     setlocale(LC_ALL, ".65001");
     worker s;
     cout << "Введите ФИО сотрудника: ";
    getline(cin, s.fio);
    cout << "Введите количество отработанных дней: ";
    cin >> s.days;
    cout << "Введите оплату за день: ";
    cin >> s.sal;
    cout << "Введите размер премии: ";
    cin >> s.prem;
    cout << "Зарплата " << s.fio << " равна: " << s.func();
    return 0;
}