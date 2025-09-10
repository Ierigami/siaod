#include <iostream>
#include <fstream>
#include <string>
#include<stdexcept>


using namespace std;


void createFile(const string& filename) {

    ofstream file(filename);
    if (!file.is_open()) {
        return;
    }
        string input;
        while (true)
        {
            cin >> input;
            if (input == "stop") break;
            try {
                int num = stoi(input);
                file << num << endl;
            }
            catch (const exception e) {
            }
        }
        file.close();
}

void displayFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return;
    }
    string line;
    int num;

    while (getline(file, line)) {
        try {
            int num = stoi(line);
            cout << num << endl;
        }
        catch (const invalid_argument& e) {
        }
    }
    file.close();
}

string toBinary(int num) {
    if (num == 0) return "0";

    string binary = "";
    bool isNegative = false;

    while (num > 0) {
        int bit = num % 2;
        binary = to_string(bit) + binary;
        num = num / 2;
    }

    int len = binary.size();
    int zeros = 16 - len;
    for (int i = 0; i < zeros; i++) {
        binary = '0' + binary;
    }

    return binary;
}

void appNum(const string& filename) {
    ofstream file(filename, ios::app); 
    if (!file.is_open()) {
        return;
    }
    int input;
    while (true) {        
        cin >> input;
        try {
            file << input << endl;
            break;
        }
        catch (const exception& e) {
        }
    }
    file.close();
}

int getNum(const string& filename, int index) {
    ifstream file(filename);

    string line;
    int currIndex = 0;
    while (getline(file, line)) {
        if (currIndex == index) {
            int num = stoi(line);
            file.close();
            return num;
        }
        currIndex++;
    }
    return -1;
    file.close();
}

int countNum(const string& filename) {
    ifstream file(filename);

    int count = 0;
    string line;

    while (getline(file, line)) {
        try {
            stoi(line);
            count++;
        }
        catch (const exception& e) {
        }
    }

    file.close();

    return count;
}

int setBitsTo1(int num) {
    const uint16_t mask = (1 << 15) | (1 << 14) | (1 << 13); 
    return num | mask;
}

int setBitsTo0(int num) {
    const uint16_t mask = ~((1 << 12) | (1 << 14) | (1 << 3));
    return num & mask;
}



int maskOperation(int num, int n) {

    uint16_t mask = (1 << num);
    n = n | mask;

    return n;
}



int main() {
    setlocale(0, "");
    string filename, outpFile, outpFilename;
    int bitAction, selectFile;

    cout << "Для начала работы выберите файл:\n   Уже существующий - 1. Создать новый - 2.\n   Ввод: ";
    cin >> selectFile;

    while (true) {
        cout << "Введите имя файла: ";
        cin >> filename;
        if (selectFile == 1) {
            ifstream file(filename);
            if (!file.is_open()) {
                cout << "Ошибка открытия файла. Проверьте наличие файла в директории" << endl;
                continue;
            }
            else break;
        }
        else if (selectFile == 2) {
            createFile(filename);
            break;
        }
        else {
            cout << "Неправильный ввод. Попробуйте еще раз." << endl;
            continue;
        }
    }
    int action;

    do {
        cout << "\n=== Меню программы ===" << endl;
        cout << "1. Вывести содержимое файла." << endl;
        cout << "2. Добавить число в файл." << endl;
        cout << "3. Получить число по индексу." << endl;
        cout << "4. Количество чисел в файле." << endl;
        cout << "5. Битовые операции над числами" << endl;
        cout << "0. Выход." << endl;
        cout << "Выберите действие над файлом: ";
        cin >> action;

        try {
            switch (action) {
            case 1: {
                cout << "\nВведите имя файла : ";
                displayFile(filename);
                break;
            }
            case 2: {
                cout << "\nВведите число: ";
                appNum(filename);
                break;
            }
            case 3: {
                int index;
                cout << "Введите индекс числа: ";
                cin >> index;
                if (getNum(filename, index) == -1) {
                    cout << "Числа с таким индексом не существует. " << endl;
                }
                else {
                    int number = getNum(filename, index);
                    cout << "Число с индексом " << index << ": " << number << endl;
                }
                break;
            }
            case 4: {
                cout << "Количество чисел в файле - " << countNum(filename) << endl;
                break;
            }
            case 5: {

                cout << "Введите имя выходного файла: ";
                cin >> outpFilename;

                ifstream inpFile(filename);
                ofstream outpFile(outpFilename);

                if (!inpFile.is_open()) {
                    throw runtime_error("Ошибка открытия входного файла: " + filename);
                }
                if (!outpFile.is_open()) {
                    throw runtime_error("Ошибка создания выходного файла: " + outpFilename);
                }

                string line;
                int num, result;


                do {
                    cout << "1.Заменить 3 старших бита на 1." << endl;
                    cout << "2.Заменить биты 3, 12, 14 на 0" << endl;
                    cout << "3.Умножить на 8" << endl;
                    cout << "4.Разделить на 8" << endl;
                    cout << "5.Использовать маску" << endl << endl;

                    cout << "Введите число: ";
                    cin >> bitAction;

                    switch (bitAction) {
                    case 1: {
                        while (getline(inpFile, line)) {
                            try {
                                num = stoi(line);
                                result = setBitsTo1(num);
                                outpFile << num << " -> " << result << " ; "
                                    << toBinary(num) << " -> " << toBinary(result) << endl;  
                            }
                            catch (const exception& e) {
                                continue;
                            }

                        }
                        cout << "Операция выполнена. Результат записан в файл: " << outpFilename << endl;
                        break;
                    }
                    case 2: {
                        while (getline(inpFile, line)) {
                            try {
                                num = stoi(line);
                                result = setBitsTo0(num);
                                outpFile << num << " -> " << result << " ; "
                                    << toBinary(num) << " -> " << toBinary(result) << endl;
                            }
                            catch (const exception& e) {
                                continue;
                            }

                        }
                        cout << "Операция выполнена. Результат записан в файл: " << outpFilename << endl;
                        break;
                    }
                    case 3: {
                        while (getline(inpFile, line)) {
                            try {
                                num = stoi(line);
                                result = num << 3;
                                outpFile << num << " -> " << result << " ; "
                                    << toBinary(num) << " -> " << toBinary(result) << endl;
                            }
                            catch (const exception& e) {
                                continue;
                            }
                        }
                        cout << "Операция выполнена. Результат записан в файл: " << outpFilename << endl;
                        break;
                    }
                    case 4: {
                        while (getline(inpFile, line)) {
                            try {
                                num = stoi(line);
                                result = num >> 3;  
                                outpFile << num << " -> " << result << " ; "
                                    << toBinary(num) << " -> " << toBinary(result) << endl;
                            }
                            catch (const exception& e) {
                                continue;
                            }
                        }
                        cout << "Деление на 8 выполнено. Результат в файле: " << outpFilename << endl;
                        break;
                    }
                    case 5: {
                        int num, n;
                        cout << "Введите номер бита n (0-15): ";
                        cin >> num;

                        if (num < 0 || num > 15) {
                            cout << "\nОшибка: n должно быть от 0 до 15" << endl;
                            break;
                        }

                        while (getline(inpFile, line)) {
                            try {
                                n = stoi(line);
                                result = maskOperation(num, n);
                                outpFile << num << " -> " << result << " ; "
                                    << toBinary(num) << " -> " << toBinary(result) << endl;
                                cout << "Установка бита " << n << ": " << num << " -> " << result << " ; "
                                    << toBinary(num) << " -> " << toBinary(result) << endl;
                            }
                            catch (const exception& e) {
                                continue;
                            }
                        }
                        cout << "Установка " << n << "-го бита выполнена. Результат в файле: " << outpFilename << endl;
                        break;
                    }
                    case 0: {
                        cout << "Выход из программы." << endl;
                        break;
                    }
                    default: {
                        cout << "Неверный выбор операции" << endl;
                        break;
                    }
                    }
                } while (bitAction != 0);
                inpFile.close();
                outpFile.close();
                break;
            }

            case 0: {
                cout << "Выход из программы." << endl;
                break;
            }
            }
        }
        catch(const exception& e) {
            cout << "Ошибка: " << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    while (action != 0);
}
    
