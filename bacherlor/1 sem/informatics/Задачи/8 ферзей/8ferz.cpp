#include <iostream>

using namespace std;

const int size_arr = 8;
int arr[size_arr][size_arr]{};
int attempt = 0;
const int target = 92;

// Сохранённое решение (номер столбца для каждой строки)
int solution[size_arr];
bool found = false;

void show()
{
    for (int i = 0; i < size_arr; i++)
    {
        for (int j = 0; j < size_arr; j++)
            cout << (arr[i][j] ? "1 " : "# ");
        cout << endl;
    }
}

// Показ доски с выделением только что поставленного ферзя (символ '*')
void showStep(int currentRow)
{
    for (int i = 0; i < size_arr; i++)
    {
        for (int j = 0; j < size_arr; j++)
        {
            if (i == currentRow && arr[i][j]) cout << "* ";
            else if (arr[i][j])               cout << "1 ";
            else                              cout << "# ";
        }
        cout << endl;
    }
}

bool check(int row, int col)
{
    for (int i = 0; i < row; i++)
        if (arr[i][col])
            return false;

    for (int i = 1; row - i >= 0 && col - i >= 0; i++)
        if (arr[row - i][col - i])
            return false;

    for (int i = 1; row - i >= 0 && col + i < size_arr; i++)
        if (arr[row - i][col + i])
            return false;

    return true;
}

void game(int row)
{
    if (row == size_arr)
    {
        attempt++;
        if (attempt == target)
        {
            // Запоминаем решение
            for (int i = 0; i < size_arr; i++)
                for (int j = 0; j < size_arr; j++)
                    if (arr[i][j]) solution[i] = j;
            found = true;
        }
        return;
    }

    for (int col = 0; col < size_arr; col++)
        if (check(row, col))
        {
            arr[row][col] = 1;
            game(row + 1);
            arr[row][col] = 0;
        }
}

int main()
{
    setlocale(LC_ALL, ".65001");
    game(0);

    if (!found)
    {
        cout << "Решение #" << target << " не найдено" << endl;
        return 0;
    }

    // Очищаем доску и «проигрываем» найденное решение построчно
    for (int i = 0; i < size_arr; i++)
        for (int j = 0; j < size_arr; j++)
            arr[i][j] = 0;

    cout << "=== Построчная расстановка ферзей (решение #" << target << ") ===\n\n";

    for (int row = 0; row < size_arr; row++)
    {
        arr[row][solution[row]] = 1;
        cout << "Шаг " << (row + 1) << ": ставим ферзя в строку " << row
             << ", столбец " << solution[row] << "  (* - только что поставлен)\n";
        showStep(row);
        cout << endl;
    }

    cout << "Итоговое решение:\n";
    show();

    return 0;
}