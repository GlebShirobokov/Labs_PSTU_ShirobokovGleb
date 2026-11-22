#include <iostream>


using namespace std;

void han(int n, int start, int point, int tmp){
    if(n <= 0) return;
    han(n-1, start, tmp, point);
    cout << start << " => " << point << endl;
    han(n-1, tmp, point, start);
}

int main(){
    int n;
    cout << "Enter the number of disks: "; 
    cin >> n;
    han(n, 1, 3, 2);
    return 0;
} 