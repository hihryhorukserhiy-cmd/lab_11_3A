#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Spec { ME, MF, FI, IM, KN };
const char* SpecStr[] = { "МЕ", "МФ", "ФІ", "ІМ", "КН" };

struct Student {
    char prizv[64];
    unsigned kurs;
    Spec spec;
    unsigned phys;
    unsigned math;
    unsigned inf;
};


void Create(const char* fName);
void Print(const char* fName);
bool IsGreater(const Student& a, const Student& b);
void Sort(const char* fName);
void IndexSort(const char* fName, const char* idxName);
void PrintIndexed(const char* fName, const char* idxName);
int BinSearch(const char* fName, const char* prizv, Spec spec, unsigned inf);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fName[100];
    char idxName[100] = "index.dat";
    cout << "Введіть ім'я файлу даних: "; cin >> fName;

    int menuItem;
    do {
        cout << "\nМеню:" << endl;
        cout << "[1] Створити/Доповнити файл:" << endl;
        cout << "[2] Вивести вміст файлу:" << endl;
        cout << "[3] Впорядкувати дані (фізично):" << endl;
        cout << "[4] Індексне впорядкування та вивід:" << endl;
        cout << "[5] Бінарний пошук за прізвищем та оцінкою з інформатики:" << endl;
        cout << "[0] Вихід:" << endl;
        cout << "Вибір: "; cin >> menuItem;

        switch (menuItem) {
        case 1: 
            Create(fName); 
            break;
        case 2:
            Print(fName); 
            break;
        case 3: 
            Sort(fName); 
            break;
        case 4:
            IndexSort(fName, idxName);
            PrintIndexed(fName, idxName);
            break;
        case 5: {

            char searchPrizv[64];
            int s, searchInf;
			cout << "Введіть ключі пошуку:" << endl;
            cout << "Прізвище: "; cin >> searchPrizv;
            cout << "Спеціальність (0-ME, 1-MF, 2-FI, 3-IM, 4-KN): "; cin >> s;
            cout << "Оцінка з інформатики: "; cin >> searchInf;
            cout << endl;
            int res = BinSearch(fName, searchPrizv, (Spec)s, searchInf);
            if (res != -1) cout << "Знайдено студента в позиції: " << res + 1 << endl;
            else cout << "Не знайдено." << endl;
            break;
        }
        }
    } while (menuItem != 0);

    return 0;
}

void Create(const char* fName) {
    ofstream f(fName, ios::binary | ios::app); 
    char ch;
    do {
        Student s;
		cout << "Студент #" << (f.tellp() / sizeof(Student)) + 1 << endl;
        cout << "Прізвище: "; cin >> s.prizv;
        cout << "Курс: "; cin >> s.kurs;
        int spec;
        cout << "Спеціальність (0 - МЕ, 1 - МФ, 2 - ФІ, 3 - ІМ, 4 - КН): "; cin >> spec;
        s.spec = (Spec)spec;
        cout << "Оцінка з фізики: "; cin >> s.phys;
        cout << "Оцінка з математики: "; cin >> s.math;
		cout << "Оцінка з інформатики: "; cin >> s.inf;

        f.write((char*)&s, sizeof(Student));
            cout << "Продовжити? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
}

void Print(const char* fName) {
    ifstream f(fName, ios::binary);
    if (!f) { cout << "Помилка при відкритті/зчитуванні файлу" << endl; return; }

    Student s;
    int i = 1;
    cout << "============================================================================================================================" << endl;
    cout << "|  #  |    Прізвище    |  Курс  |   Спеціальність   |   Оцінка з фізики   |  Оцінка з математики  |   Оцінка з інформатики |" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------------" << endl;

    while (f.read((char*)&s, sizeof(Student))) 
    {        
       cout << "|" << setw(5) << i++ 
            << "|" << setw(16) << s.prizv
            << "|" << setw(8) << s.kurs 
            << "|" << setw(19) << SpecStr[s.spec]
            << "|" << setw(21) << s.phys 
            << "|" << setw(23) << s.math
            << "|" << setw(24) << s.inf 
            << "|" << endl;
    }
    cout << "============================================================================================================================" << endl;
}


bool IsGreater(const Student& a, const Student& b) {
    if (a.inf < b.inf) return true; 
    if (a.inf > b.inf) return false;
    if (a.spec > b.spec) return true;
    if (a.spec < b.spec) return false;
    return strcmp(a.prizv, b.prizv) > 0; 
}

void Sort(const char* fName) {
    fstream f(fName, ios::binary | ios::in | ios::out);
	f.seekg(0, ios::end); // Переміщуємо вказівник на кінець файлу, щоб визначити кількість записів
	int size = f.tellg() / sizeof(Student);  // Кількість записів у файлі

        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                Student s1, s2;
                f.seekg(j * sizeof(Student));
                f.read((char*)&s1, sizeof(Student));
                f.read((char*)&s2, sizeof(Student));

                if (IsGreater(s1, s2)) {
					f.seekp(j * sizeof(Student)); // Повертаємося до позиції першого запису
					f.write((char*)&s2, sizeof(Student)); // Записуємо другий запис на позицію першого
					f.write((char*)&s1, sizeof(Student)); // Записуємо перший запис на позицію другого
                }
            }
        }
}

void IndexSort(const char* fName, const char* idxName) {
    ifstream f(fName, ios::binary);
    f.seekg(0, ios::end);
	int n = f.tellg() / sizeof(Student); // Кількість записів

    int* I = new int[n];
    for (int i = 0; i < n; i++) I[i] = i;

    for (int i = 1; i < n; i++) {
        int val = I[i];
        int j = i - 1;

        Student si, sj;
		f.seekg(val * sizeof(Student)); // Читаємо запис, який потрібно вставити
		f.read((char*)&si, sizeof(Student)); // Читаємо запис для порівняння

        while (j >= 0) {
			f.seekg(I[j] * sizeof(Student)); 
			f.read((char*)&sj, sizeof(Student)); 
            if (IsGreater(sj, si)) { 
                I[j + 1] = I[j]; 
                j--; 
            }
            else break;
        }
        I[j + 1] = val;
    }

	ofstream idxF(idxName, ios::binary); 
	idxF.write((char*)I, n * sizeof(int)); // Записуємо масив індексів у файл
    delete[] I;
}

void PrintIndexed(const char* fName, const char* idxName) {
    ifstream f(fName, ios::binary);
    ifstream idxF(idxName, ios::binary);

	if (!f || !idxF) 
    {
        cout << "Помилка при відкритті/зчитуванні файлу" << endl; 
        return;
    }

    idxF.seekg(0, ios::end);
	int n = idxF.tellg() / sizeof(int); // Кількість індексів
    idxF.seekg(0);

    cout << "\n--- Індексний вивід ---" << endl;
    cout << "============================================================================================================================" << endl;
    cout << "|  #  |    Прізвище    |  Курс  |   Спеціальність   |   Оцінка з фізики   |  Оцінка з математики  |   Оцінка з інформатики |" << endl;
    cout << "----------------------------------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < n; i++) {
        int idx;
		idxF.read((char*)&idx, sizeof(int)); // Читаємо індекс з допоміжного файлу
        f.seekg(idx * sizeof(Student)); // Переходимо до потрібного запису в основному файлі
        Student s;
        f.read((char*)&s, sizeof(Student));
        cout << "|" << setw(5) << i + 1
             << "|" << setw(16) << s.prizv
             << "|" << setw(8) << s.kurs
             << "|" << setw(19) << SpecStr[s.spec]
             << "|" << setw(21) << s.phys
             << "|" << setw(23) << s.math
             << "|" << setw(24) << s.inf
             << "|" << endl;
        cout << "============================================================================================================================" << endl;
    }

    f.close();
	idxF.close();
         
}

int BinSearch(const char* fName, const char* prizv, Spec spec, unsigned inf) {
    ifstream f(fName, ios::binary);
    if (!f) return -1;

    f.seekg(0, ios::end);
    int L = 0;
	int R = (f.tellg() / sizeof(Student)) - 1; // Межі для бінарного пошуку

    while (L <= R) {
        int m = (L + R) / 2;
		f.seekg(m * sizeof(Student)); // Перехід до середини поточного діапазону
        Student s;
        f.read((char*)&s, sizeof(Student));

        if (s.inf == inf && s.spec == spec && strcmp(s.prizv, prizv) == 0)
            return m;

        Student key;
        key.inf = inf;
		key.spec = spec;
		strcpy_s(key.prizv, prizv);

        if (IsGreater(s, key)) 
            R = m - 1;
        else
            L = m + 1;
    }
    return -1;
}