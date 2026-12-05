// Програма формує бінарний файл із дійсних чисел засобами файлових потоків С++, 
// знаходить у ньому максимальну й мінімальну компоненти, записує їх у новий файл
// та виводить його вміст на екран.
#include <iostream>
#include <fstream>

using namespace std;

// Формування бінарного файлу з дійсних чисел, введених з клавіатури
void CreateBIN_CPP(const char* fname)
{
    ofstream fout(fname, ios::binary);
    if (!fout.is_open())
    {
        cout << "Error opening file for writing!" << endl;
        return;
    }

    int n;
    cout << "Enter the number of elements: ";
    cin >> n;

    double x;
    for (int i = 0; i < n; i++)
    {
        cout << "Component [" << i + 1 << "]: ";
        cin >> x;
        fout.write((char*)&x, sizeof(x));
    }

    fout.close();
}

// Виведення вмісту бінарного файлу на екран
void PrintBIN_CPP(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
    {
        cout << "Error opening file for reading!" << endl;
        return;
    }

    cout << "\nContent of file \"" << fname << "\":" << endl;
    double x;
    while (fin.read((char*)&x, sizeof(x)))
    {
        cout << x << "  ";
    }
    cout << endl;

    fin.close();
}

// Пошук мінімальної та максимальної компоненти у бінарному файлі
// Повертає true, якщо файл не порожній, і false — якщо порожній або не відкрився
bool FindMinMax_CPP(const char* fname, double& minVal, double& maxVal)
{
    ifstream fin(fname, ios::binary);
    if (!fin.is_open())
        return false;

    double x;
    // Зчитуємо першу компоненту як початкові min та max
    if (!fin.read((char*)&x, sizeof(x)))
    {
        fin.close();
        return false;
    }

    minVal = x;
    maxVal = x;

    // Покомпонентно переглядаємо решту файлу
    while (fin.read((char*)&x, sizeof(x)))
    {
        if (x < minVal)
            minVal = x;
        if (x > maxVal)
            maxVal = x;
    }

    fin.close();
    return true;
}

// Запис максимальної та мінімальної компоненти у результуючий файл
void ProcessBIN_CPP(const char* srcName, const char* dstName)
{
    double minVal = 0.0, maxVal = 0.0;
    if (!FindMinMax_CPP(srcName, minVal, maxVal))
    {
        cout << "File is empty or not found. Processing failed." << endl;
        return;
    }

    ofstream fout(dstName, ios::binary);
    if (!fout.is_open())
    {
        cout << "Error creating result file!" << endl;
        return;
    }

    // Записуємо спочатку максимальну, потім мінімальну компоненту
    fout.write((char*)&maxVal, sizeof(maxVal));
    fout.write((char*)&minVal, sizeof(minVal));

    fout.close();
}

int main()
{
    char srcName[100];
    char dstName[100];

    cout << "Enter input file name (e.g., data_cpp.bin): ";
    cin >> srcName;

    CreateBIN_CPP(srcName);
    PrintBIN_CPP(srcName);

    cout << "\nEnter result file name (e.g., res_cpp.bin): ";
    cin >> dstName;

    ProcessBIN_CPP(srcName, dstName);
    PrintBIN_CPP(dstName);

    return 0;
}