#include <iostream>
using namespace std;

struct ADV
{
    int show;
    double percent;
    double prib;
    double func(){
        return show*percent*prib;
    }
};


int main(){
    setlocale(LC_ALL,".65001");
    ADV s;
    cout << "Введите количество показанных объявлений: ";
    cin >> s.show;
    cout << "Введите процент постетителей, которые нажали на объявление: ";
    cin >> s.percent;
    cout << "Введите сколько заработано в среденм от нажатия: ";
    cin >> s.prib;
    cout << "Доход: ";
    cout << s.func();
    return 0;
}