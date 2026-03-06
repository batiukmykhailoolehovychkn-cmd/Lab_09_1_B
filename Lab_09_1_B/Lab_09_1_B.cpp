#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>

using namespace std;

// Перелік спеціальностей
enum Speciality { ME, MF, FI, INF, KN };
string specStr[] = { "Мат. та ек.", "Фіз. та інф.", "Фіз. вихов.", "Інформатика", "Комп. науки" };

struct Student {
    string prizv;
    int kurs;
    Speciality speciality;
    int physics;
    int math;
    union {
        int programming;       // для KN
        int numericalMethods;  // для IN 
        int pedagogy;          // для інших 
    };
};

void Create(Student* s, const int N);
void Print(Student* s, const int N);
void AveragePerSubject(Student* s, const int N);
int CountGoodPhysics(Student* s, const int N);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів: "; cin >> N;

    Student* s = new Student[N]; // Динамічний масив

    Create(s, N);
    Print(s, N);

    cout << endl << "--- Результати опрацювання ---" << endl;
    AveragePerSubject(s, N);

    int countGoodPhys = CountGoodPhysics(s, N);
    cout << "Кількість студентів з оцінками '5' або '4' з фізики: " << countGoodPhys << endl;

    delete[] s;
    return 0;
}

void Create(Student* s, const int N) {
    int spec;
    for (int i = 0; i < N; i++) {
        cout << "Студент № " << i + 1 << ":" << endl;
        cin.get(); cin.sync();

        cout << " Прізвище: "; getline(cin, s[i].prizv);
        cout << " Курс: "; cin >> s[i].kurs;
        cout << " Спеціальність (0-ME, 1-MF, 2-FI, 3-IN, 4-KN): "; cin >> spec;
        s[i].speciality = (Speciality)spec;

        cout << " Оцінка з фізики: "; cin >> s[i].physics;
        cout << " Оцінка з математики: "; cin >> s[i].math;

        // Введення оцінки в об'єднання залежно від спеціальності
        switch (s[i].speciality) {
        case KN:
            cout << " Оцінка з програмування: "; cin >> s[i].programming;
            break;
        case INF:
            cout << " Оцінка з чисельних методів: "; cin >> s[i].numericalMethods;
            break;
        default:
            cout << " Оцінка з педагогіки: "; cin >> s[i].pedagogy;
            break;
        }
        cout << endl;
    }
}

void Print(Student* s, const int N) {
    cout << "===============================================================================================" << endl;
    cout << "| № | Прізвище     | Курс | Спеціальність | Фізика | Матем. | Прогр. | Чис. мет. | Педагогіка |" << endl;
    cout << "-----------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < N; i++) {
        cout << "| " << setw(1) << i + 1 << " ";
        cout << "| " << setw(13) << left << s[i].prizv;
        cout << "| " << setw(4) << right << s[i].kurs << " ";
        cout << "| " << setw(14) << left << specStr[s[i].speciality];
        cout << "| " << setw(6) << right << s[i].physics << " ";
        cout << "| " << setw(6) << right << s[i].math << " ";

        // Вивід лише однієї клітинки з об'єднання
        switch (s[i].speciality) {
        case KN:
            cout << "| " << setw(6) << s[i].programming << " | " << setw(9) << " " << " | " << setw(10) << " " << " |" << endl;
            break;
        case INF:
            cout << "| " << setw(6) << " " << " | " << setw(9) << s[i].numericalMethods << " | " << setw(10) << " " << " |" << endl;
            break;
        default:
            cout << "| " << setw(6) << " " << " | " << setw(9) << " " << " | " << setw(10) << s[i].pedagogy << " |" << endl;
            break;
        }
    }
    cout << "===============================================================================================" << endl;
}

void AveragePerSubject(Student* s, const int N) {
    double sumP = 0, sumM = 0, sumProg = 0, sumNum = 0, sumPed = 0;
    int countProg = 0, countNum = 0, countPed = 0;

    for (int i = 0; i < N; i++) {
        sumP += s[i].physics;
        sumM += s[i].math;

        // Опрацювання специфічних предметів з об'єднання
        switch (s[i].speciality) {
        case KN: sumProg += s[i].programming; countProg++; break;
        case INF: sumNum += s[i].numericalMethods; countNum++; break;
        default: sumPed += s[i].pedagogy; countPed++; break;
        }
    }

    cout << "Середній бал з фізики:     " << fixed << setprecision(2) << sumP / N << endl;
    cout << "Середній бал з математики: " << sumM / N << endl;
    if (countProg > 0) cout << "Середній бал з програмування: " << sumProg / countProg << endl;
    if (countNum > 0) cout << "Середній бал з чисельних методів: " << sumNum / countNum << endl;
    if (countPed > 0) cout << "Середній бал з педагогіки: " << sumPed / countPed << endl;
}

int CountGoodPhysics(Student* s, const int N) {
    int count = 0;
    for (int i = 0; i < N; i++) {
        if (s[i].physics == 4 || s[i].physics == 5) count++;
    }
    return count;
}