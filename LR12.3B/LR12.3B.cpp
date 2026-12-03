// Умова (ЛР-12.3, рівень В, варіант 1):
// Сформувати бінарний файл структур з об'єднанням, що містять: прізвище студента,
// курс, спеціальність (перелік), оцінки з фізики, математики та третю оцінку через
// об'єднання (програмування — для КН, чисельні методи — для Інформатики, педагогіка — для інших).
// Вивести файл у вигляді таблиці з 9 клітинками (заголовок і шапка).
// Передбачити меню та контроль помилок при введенні даних. Усі дії — у файлі.
// 1. Фізично впорядкувати файл: спочатку за спеціальністю, далі за курсом, потім за прізвищем (алфавітний порядок).
// 2. Побудувати індексний файл за тими самими критеріями впорядкування.
// 3. Бінарним пошуком визначити, чи навчається студент із вказаним прізвищем на вказаній спеціальності та курсі.

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string>
#include <limits>
#include <sstream>
#include <cctype>
#include <cstdlib>
using namespace std;

// Enum order follows the Ukrainian specialty names.
enum Specialty { INF, CS, ME, TE, PI };

union Grade
{
    int programming;
    int numerical;
    int pedagogy;
};

struct Student
{
    char surname[40];
    int course;
    Specialty specialty;
    int physics, math;
    Grade third;
};

const char* specialtyName(Specialty s);
int readInt(const char* prompt, int min, int max);
void readKey(Student& s);
void setThird(Student& s, int grade);
bool createFile(const string& name);
void printHeader();
void printRow(const Student& s, int i);
void printFile(const string& name);
int compare(const Student& a, const Student& b);
int fileCount(fstream& f, int size);
Student readAt(fstream& f, int i);
void writeAt(fstream& f, int i, const Student& s);
bool physicalSort(const string& name);
int readIndex(fstream& idx, int i);
void writeIndex(fstream& idx, int i, int value);
bool buildIndex(const string& name, const string& indexName);
void printIndexed(const string& name, const string& indexName);
int binarySearch(const string& name, const string& indexName, const Student& key);

#ifndef UNIT_TEST
int main()
{
    string name;
    cout << "Data file name: ";
    cin >> name;

    string indexName = name + ".idx";
    bool indexReady = false;
    int choice;

    do
    {
        cout << "\n1 Create | 2 Print | 3 Physical sort\n"
            << "4 Index sort | 5 Binary search | 0 Exit\n";
        choice = readInt("Choice: ", 0, 5);

        switch (choice)
        {
        case 1:
            indexReady = false;
            if (!createFile(name)) cout << "File error\n";
            break;
        case 2:
            printFile(name);
            break;
        case 3:
            indexReady = false;
            if (physicalSort(name)) printFile(name);
            else cout << "File error\n";
            break;
        case 4:
            indexReady = buildIndex(name, indexName);
            if (indexReady) printIndexed(name, indexName);
            else cout << "File error\n";
            break;
        case 5:
            if (!indexReady) indexReady = buildIndex(name, indexName);
            if (!indexReady) { cout << "File error\n"; break; }
            {
                Student key = {};
                readKey(key);
                int pos = binarySearch(name, indexName, key);
                if (pos == -1) cout << "Student not found\n";
                else cout << "Student found, record " << pos + 1 << endl;
            }
            break;
        }
    } while (choice != 0);

    return 0;
}
#endif

const char* specialtyName(Specialty s)
{
    switch (s)
    {
    case INF: return "Informatics";
    case CS: return "Computer Science";
    case ME: return "Math & Economics";
    case TE: return "Technology Ed.";
    case PI: return "Physics & Inf.";
    }
    return "Unknown";
}

int readInt(const char* prompt, int min, int max)
{
    int x;
    string token;
    while (true)
    {
        cout << prompt;
        if (!(cin >> token)) exit(1);
        istringstream input(token);
        char extra;
        if (input >> x && !(input >> extra) && x >= min && x <= max)
            return x;
        cout << "Invalid input. Try again.\n";
    }
}

void readKey(Student& s)
{
    string name;
    do
    {
        cout << "Surname (Latin letters): ";
        if (!(cin >> name)) exit(1);
    } while (name.size() >= sizeof(s.surname) ||
        name.find_first_not_of(
            "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz-'")
        != string::npos);
    strcpy_s(s.surname, sizeof(s.surname), name.c_str());

    s.course = readInt("Course (1-6): ", 1, 6);
    cout << "0-INF, 1-CS, 2-ME, 3-TE, 4-PI\n";
    s.specialty = (Specialty)readInt("Specialty: ", 0, 4);
}

void setThird(Student& s, int grade)
{
    if (s.specialty == CS) s.third.programming = grade;
    else if (s.specialty == INF) s.third.numerical = grade;
    else s.third.pedagogy = grade;
}

bool createFile(const string& name)
{
    ofstream f(name, ios::binary);
    if (!f) return false;

    int n = readInt("Student count: ", 1, 1000);
    for (int i = 0; i < n; i++)
    {
        cout << "Student " << i + 1 << endl;
        Student s = {};
        readKey(s);
        s.physics = readInt("Physics (2-5): ", 2, 5);
        s.math = readInt("Math (2-5): ", 2, 5);

        if (s.specialty == CS)
            setThird(s, readInt("Programming (2-5): ", 2, 5));
        else if (s.specialty == INF)
            setThird(s, readInt("Numerical methods (2-5): ", 2, 5));
        else
            setThird(s, readInt("Pedagogy (2-5): ", 2, 5));

        f.write((char*)&s, sizeof(s));
        if (!f) return false;
    }

    f.close();
    return !f.fail();
}

void printHeader()
{
    cout << "\nSTUDENTS\n" << left
        << setw(4) << "No" << setw(16) << "Surname"
        << setw(7) << "Course" << setw(20) << "Specialty"
        << setw(6) << "Phys" << setw(6) << "Math"
        << setw(6) << "Prog" << setw(6) << "Num"
        << setw(6) << "Ped" << endl;
}

void printRow(const Student& s, int i)
{
    cout << left << setw(4) << i << setw(16) << s.surname
        << setw(7) << s.course
        << setw(20) << specialtyName(s.specialty)
        << setw(6) << s.physics << setw(6) << s.math;

    if (s.specialty == CS)
        cout << setw(6) << s.third.programming << setw(6) << "-"
        << setw(6) << "-";
    else if (s.specialty == INF)
        cout << setw(6) << "-" << setw(6) << s.third.numerical
        << setw(6) << "-";
    else
        cout << setw(6) << "-" << setw(6) << "-"
        << setw(6) << s.third.pedagogy;

    cout << endl;
}

void printFile(const string& name)
{
    ifstream f(name, ios::binary);
    if (!f) { cout << "File error\n"; return; }

    printHeader();
    Student s;
    int i = 1;
    while (f.read((char*)&s, sizeof(s)))
        printRow(s, i++);
}

// Comparison by specialty, course, then surname.
int compare(const Student& a, const Student& b)
{
    if (a.specialty != b.specialty)
        return (int)a.specialty - (int)b.specialty;
    if (a.course != b.course) return a.course - b.course;

    int i = 0;
    while (a.surname[i] && b.surname[i])
    {
        int x = tolower((unsigned char)a.surname[i]);
        int y = tolower((unsigned char)b.surname[i]);
        if (x != y) return x - y;
        i++;
    }
    return a.surname[i] - b.surname[i];
}

int fileCount(fstream& f, int size)
{
    f.clear();
    f.seekg(0, ios::end);
    return (int)(f.tellg() / size);
}

// Direct access to a record in the data file.
Student readAt(fstream& f, int i)
{
    Student s = {};
    f.seekg((long)i * sizeof(s), ios::beg);
    f.read((char*)&s, sizeof(s));
    return s;
}

void writeAt(fstream& f, int i, const Student& s)
{
    f.seekp((long)i * sizeof(s), ios::beg);
    f.write((const char*)&s, sizeof(s));
}

// Bubble sort: swaps records directly in the file.
bool physicalSort(const string& name)
{
    fstream f(name, ios::in | ios::out | ios::binary);
    if (!f) return false;

    int n = fileCount(f, sizeof(Student));
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
        {
            Student a = readAt(f, j);
            Student b = readAt(f, j + 1);
            if (compare(a, b) > 0)
            {
                writeAt(f, j, b);
                writeAt(f, j + 1, a);
            }
        }

    f.close();
    return !f.fail();
}

int readIndex(fstream& idx, int i)
{
    int value = -1;
    idx.seekg((long)i * sizeof(int), ios::beg);
    idx.read((char*)&value, sizeof(value));
    return value;
}

void writeIndex(fstream& idx, int i, int value)
{
    idx.seekp((long)i * sizeof(int), ios::beg);
    idx.write((char*)&value, sizeof(value));
}

// Sorts record numbers, leaving the source file unchanged.
bool buildIndex(const string& name, const string& indexName)
{
    fstream f(name, ios::in | ios::binary);
    if (!f) return false;

    fstream idx(indexName, ios::in | ios::out |
        ios::binary | ios::trunc);
    if (!idx) return false;

    int n = fileCount(f, sizeof(Student));
    for (int i = 0; i < n; i++) writeIndex(idx, i, i);

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
        {
            int a = readIndex(idx, j);
            int b = readIndex(idx, j + 1);
            if (compare(readAt(f, a), readAt(f, b)) > 0)
            {
                writeIndex(idx, j, b);
                writeIndex(idx, j + 1, a);
            }
        }

    idx.close();
    return !f.fail() && !idx.fail();
}

void printIndexed(const string& name, const string& indexName)
{
    fstream f(name, ios::in | ios::binary);
    fstream idx(indexName, ios::in | ios::binary);
    if (!f || !idx) { cout << "File error\n"; return; }

    int n = fileCount(idx, sizeof(int));
    printHeader();
    for (int i = 0; i < n; i++)
    {
        int pos = readIndex(idx, i);
        printRow(readAt(f, pos), pos + 1);
    }
}

// Binary search in the index-ordered file. Returns record number.
int binarySearch(const string& name, const string& indexName,
    const Student& key)
{
    fstream f(name, ios::in | ios::binary);
    fstream idx(indexName, ios::in | ios::binary);
    if (!f || !idx) return -1;

    int left = 0, right = fileCount(idx, sizeof(int)) - 1;
    while (left <= right)
    {
        int mid = (left + right) / 2;
        int pos = readIndex(idx, mid);
        int cmp = compare(readAt(f, pos), key);
        if (cmp == 0) return pos;
        if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}
