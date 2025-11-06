#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>
#include <cctype>  // для isalpha, isdigit
#include <sys/stat.h> // для проверки размера файла
using namespace std;

struct Student {
    string name;
    int height;
    int weight;
    Student() : name(""), height(0), weight(0) {}
};

// Проверка: имя должно содержать только буквы
bool valid_name(const string& s) {
    for (char c : s) {
        if (!(isalpha((unsigned char)c))) // допускаем только буквы
            return false;
    }
    return !s.empty();
}

// Проверка: строка состоит только из цифр
bool valid_positive_number(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit((unsigned char)c)) return false;
    }
    return true;
}

// Преобразовать строку в число и проверить диапазон
bool parse_int_in_range(const string& s, int& value, int min, int max) {
    if (!valid_positive_number(s)) return false;
    value = stoi(s);
    return (value >= min && value <= max);
}

// Получить размер файла
long get_file_size(const string& filename) {
    struct _stat info;
    if (_stat(filename.c_str(), &info) == 0)
        return info.st_size;
    return 0;
}

int main() {
    setlocale(LC_ALL, "rus");

    const char* f1 = "C:/Users/Дмитрий/source/repos";
    const char* f2 = "C:/Users/Дмитрий/source/repos";

    int mode;
    cout << "Выберите режим работы:\n1 - текстовый\n2 - бинарный\n> ";
    cin >> mode;

    string ext = (mode == 1) ? ".txt" : ".bin";
    string file1 = string(f1) + ext;
    string file2 = string(f2) + ext;

    cout << "Клиент запущен..." << endl;

    while (true) {
        Student s;

        // --- Ввод имени ---
        while (true) {
            cout << "\nВведите имя (только буквы): ";
            cin >> s.name;
            if (!valid_name(s.name)) {
                cout << "Ошибка: имя должно содержать только буквы без цифр, символов и пробелов." << endl;
                continue;
            }
            break;
        }

        // --- Ввод роста ---
        while (true) {
            cout << "Введите рост (см): ";
            string input_h;
            cin >> input_h;
            int h = 0;
            if (!parse_int_in_range(input_h, h, 40, 300)) {
                cout << "Ошибка: рост должен быть числом от 40 до 300 (только цифры)." << endl;
                continue;
            }
            s.height = h;
            break;
        }

        // --- Ввод веса ---
        while (true) {
            cout << "Введите вес (кг): ";
            string input_w;
            cin >> input_w;
            int w = 0;
            if (!parse_int_in_range(input_w, w, 20, 400)) {
                cout << "Ошибка: вес должен быть числом от 20 до 400 (только цифры)." << endl;
                continue;
            }
            s.weight = w;
            break;
        }

        // --- Отправляем запрос ---
        if (mode == 1) {
            ofstream fout(file1, ios::app);
            fout << s.name << " " << s.height << " " << s.weight << endl;
            fout.close();
        }
        else {
            ofstream fout(file1, ios::app | ios::binary);
            size_t len = s.name.size();
            fout.write((char*)&len, sizeof(len));
            fout.write(s.name.c_str(), len);
            fout.write((char*)&s.height, sizeof(s.height));
            fout.write((char*)&s.weight, sizeof(s.weight));
            fout.close();
        }

        long prev_size = get_file_size(file2);
        cout << "Ожидание ответа сервера..." << endl;

        // --- Ждём ответа ---
        while (true) {
            long curr_size = get_file_size(file2);
            if (curr_size > prev_size) {
                if (mode == 1) {
                    ifstream fin(file2);
                    fin.seekg(prev_size);
                    string line;
                    getline(fin, line);
                    cout << "\nОтвет сервера: " << line << endl;
                    fin.close();
                }
                else {
                    ifstream fin(file2, ios::binary);
                    fin.seekg(prev_size);
                    size_t lenName;
                    fin.read((char*)&lenName, sizeof(lenName));
                    string name(lenName, ' ');
                    fin.read(&name[0], lenName);

                    size_t lenAns;
                    fin.read((char*)&lenAns, sizeof(lenAns));
                    string ans(lenAns, ' ');
                    fin.read(&ans[0], lenAns);
                    fin.close();

                    cout << "\nОтвет сервера: " << name << ": " << ans << endl;
                }
                break;
            }
            Sleep(500);
        }
    }

    return 0;
}