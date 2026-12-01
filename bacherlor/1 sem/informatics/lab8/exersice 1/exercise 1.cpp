#include <iostream>
#include<stdio.h>
#include<cstring>


using namespace std;

struct STUDENT {
	char name[40];
	char surname[40];
    char patronymic[40];
    int day;
    int month;
    int year;
    float rate;
    char address[255];
};

int poisk(STUDENT* mass, int n, int* a){
    int m = 0;
    for(int i = 0; i < n; ++i){
        int count = 1;
        for(int j = 0; j < n; ++j){
            if(i != j)
                if(mass[i].day == mass[j].day){
                    if(mass[i].month == mass[j].month){
                        if(mass[i].year == mass[j].year){ 
                            ++count;
                        }
                    }
                }        
        }
    if(count == 1) {
            a[m] = i;
            ++m;
        }
}
return m;
}

int main()
{
    setlocale(LC_ALL, ".65001");
	FILE* f = fopen("main.txt", "wb");
    FILE* tmp;
	STUDENT student, mass[30];

    if (f  == NULL) exit(1); 
    
    int n; 
    cout << "введите количество студентов "; 
    cin >> n;
    
    int* a = new int[n]();

    for(int i = 0; i < n; ++i){
        cout << "Студент № " << i+1 << endl;
        cout << "Введите фамилию: "; cin >> student.surname;
        cout << "Введите имя: "; cin >> student.name;
        cout << "Введите отчество: "; cin >> student.patronymic;
        cout << "ввидите сначала день, месяц, год рождения через пробел "; cin >> student.day >> student.month >> student.year;
        cout << "ввидиет адрес "; cin >> student.address;
        cout << "ввидиет рейтинг "; cin >> student.rate;
        cout << "\n";
        fwrite(&student, sizeof(STUDENT), 1, f);
    } 	
	fclose(f);

    f = fopen("main.txt", "rb");
    if (f  == NULL) exit(2);
    int k = 0;
    while(fread(&mass[k], sizeof(STUDENT), 1, f) == 1){
        ++k;
    }
    fclose(f);

    int m = poisk(mass, k, a);
    tmp = fopen("tmp.txt", "wb");
    if(tmp == NULL) exit(3);

    for(int i = 0; i < m; ++i){
        fwrite(&mass[a[i]], sizeof(STUDENT), 1, tmp);
    }
    fclose(tmp);


    f = fopen("tmp.txt","rb");
    if(f == NULL) exit(4);

    cout << "Студенты с уникальными датами рождения\n";
    for(int i = 0; i < m; ++i){
        fread(&student, sizeof(STUDENT), 1, f);

        cout << student.name << ' ' << student.surname << ' ' << student.patronymic
        <<"\nДата рождения " << student.day << '.' << student.month << '.' << student.year << '.'
        << "\nАдрес " << student.address << "\nРейтинг " << student.rate << endl << endl;
    }
    fclose(f);

    
    char targetSurname[40];
    cout << "\nВведите фамилию, перед которой нужно добавить студента: ";
    cin >> targetSurname;

    int pos = -1;
    for (int i = 0; i < k; ++i) {
        if (strcmp(mass[i].surname, targetSurname) == 0) {
            pos = i;
            i = k; 
        }
    }

    if (pos == -1) {
        cout << "Студент с фамилией " << targetSurname << " не найден.\n";
    } 
    else if (k >= 30) {
        cout << "Массив заполнен, добавить студента нельзя.\n";
    } 
    else {
        STUDENT newStudent;

        cout << "Введите данные нового студента:\n";
        cout << "Введите фамилию: "; cin >> newStudent.surname;
        cout << "Введите имя: "; cin >> newStudent.name;
        cout << "Введите отчество: "; cin >> newStudent.patronymic;
        cout << "Введите день, месяц, год рождения через пробел: ";
        cin >> newStudent.day >> newStudent.month >> newStudent.year;
        cout << "Введите адрес: "; cin >> newStudent.address;
        cout << "Введите рейтинг: "; cin >> newStudent.rate;

        // Сдвигаем элементы вправо, чтобы освободить место перед pos
        for (int i = k; i > pos; --i) {
            mass[i] = mass[i - 1];
        }

        mass[pos] = newStudent;
        ++k;

        // Перезаписываем main.txt с добавленным студентом
        f = fopen("main.txt", "wb");
        if (f == NULL) exit(5);

        fwrite(mass, sizeof(STUDENT), k, f);
        fclose(f);


        f = fopen("main.txt", "rb");
        if (f == NULL) exit(6);

        STUDENT temp;
        int ind = 0;

        while (fread(&temp, sizeof(STUDENT), 1, f) == 1) {
            ++ind;
            cout << ind << ") "
                 << temp.surname << ' ' << temp.name << ' ' << temp.patronymic
                 << "\nДата рождения: "
                 << temp.day << '.' << temp.month << '.' << temp.year
                 << "\nАдрес: " << temp.address
                 << "\nРейтинг: " << temp.rate
                 << endl << endl;
        }

        fclose(f);
    }


    delete[] a;
    return 0;
}