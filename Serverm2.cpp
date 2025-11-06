#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>
#include <sstream>
using namespace std;

struct Student {
    string name;
    int height;
    int weight;
    Student() : name(""), height(0), weight(0) {}
};

int main() {
    setlocale(LC_ALL, "rus");

    const char* base1 = "C:/Users/Дмитрий/source/repos";
    const char* base2 = "C:/Users/Дмитрий/source/repos";

    int mode;
    cout << "Выберите режим работы:\n1 - текстовый\n2 - бинарный\n> ";
    cin >> mode;

    string ext = (mode == 1) ? ".txt" : ".bin";
    string file1 = string(base1) + ext;
    string file2 = string(base2) + ext;

    cout << "Сервер запущен..." << endl;

    streampos prev_pos = 0;

    while (true) {
        // Узнаём текущий размер файла запросов
        streampos curr_pos = 0;
        ifstream in(file1, ios::binary | ios::ate);
        if (in) {
            streampos p = in.tellg();
            if (p != static_cast<streampos>(-1)) curr_pos = p;
        }
        // Если появились новые данные
        if (curr_pos > prev_pos) {
            Student s;
            bool parsed = false;

            if (mode == 1) {
                ifstream fin(file1);
                if (fin) {
                    fin.seekg(prev_pos);
                    string line;
                    if (getline(fin, line)) {
                        // Разбираем строку: name height weight
                        istringstream iss(line);
                        if (iss >> s.name >> s.height >> s.weight) {
                            parsed = true;
                        }
                        else {
                            // парсинг не удалось: безопасно пропустим
                            parsed = false;
                        }
                    }
                    fin.close();
                }
            }
            else {
                ifstream fin(file1, ios::binary);
                if (fin) {
                    fin.seekg(prev_pos);
                    size_t lenName = 0;
                    if (fin.read(reinterpret_cast<char*>(&lenName), sizeof(lenName))) {
                        s.name.resize(lenName);
                        if (fin.read(&s.name[0], lenName)) {
                            if (fin.read(reinterpret_cast<char*>(&s.height), sizeof(s.height))) {
                                if (fin.read(reinterpret_cast<char*>(&s.weight), sizeof(s.weight))) {
                                    parsed = true;
                                }
                            }
                        }
                    }
                    fin.close();
                }
            }

            // Обновляем prev_pos (даже если парсинг провалился, чтобы не застрять)
            prev_pos = curr_pos;

            if (!parsed) {
                cout << "Найдена неполная/неверная запись — пропускаем." << endl;
            }
            else {
                // --- Обработка данных ---
                string result;
                double ideal = (s.height - 100) * 0.9;
                if (s.weight > ideal + 5)
                    result = "Избыточный вес";
                else if (s.weight < ideal - 5)
                    result = "Недостаток веса";
                else
                    result = "Норма";

                cout << "Обработан запрос от " << s.name << " -> " << result << endl;
                // --- Отправляем ответ ---
                if (mode == 1) {
                    ofstream fout(file2, ios::app);
                    if (fout) {
                        fout << s.name << ": " << result << endl;
                        fout.close();
                    }
                    else {
                        cerr << "Не могу открыть " << file2 << " для записи (text)\n";
                    }
                }
                else {
                    ofstream fout(file2, ios::app | ios::binary);
                    if (fout) {
                        size_t lenName = s.name.size();
                        fout.write(reinterpret_cast<char*>(&lenName), sizeof(lenName));
                        fout.write(s.name.c_str(), lenName);
                        size_t lenAns = result.size();
                        fout.write(reinterpret_cast<char*>(&lenAns), sizeof(lenAns));
                        fout.write(result.c_str(), lenAns);
                        fout.close();
                    }
                    else {
                        cerr << "Не могу открыть " << file2 << " для записи (bin)\n";
                    }
                }
            }
        }

        Sleep(300);
    }

    return 0;
}