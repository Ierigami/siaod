#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <stdio.h>
#include <vector>
#include <sstream> //парс
#pragma warning(disable:4996)  
#include <filesystem>
#include <io.h>       // для Windows
#include <fcntl.h> 

using namespace std;

struct TaxiRecord {
    int num;
    char taxNum[10];
    char name[15]; //потому что хватит 
    char time[6];
    bool garage;
};


bool fileExists(const string& filename) {
    ifstream file(filename);
    return file.good();
}

bool CheckIfOpen(const string& filename) {
    ifstream file(filename);
    if (file.is_open()) {
        return true;
    }
    else {
        return false;
    }
}

void displayFile(const string& filename) {
    ifstream file(filename);
    string line;
    int num;

    while (getline(file, line)) {
            cout << line << endl;
    }
    file.close();
}

void textToBinary(const string& textFilename, const string& binaryFilename) { //считка 
    ifstream textFile(textFilename);
    ofstream binaryFile(binaryFilename, ios::binary);

    TaxiRecord record; //в стеке, удаляется, стат 
    string line;

    while (getline(textFile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        vector<string> words;
        string word;

        while (ss >> word) { //считали в вектор 
            words.push_back(word);
        }

        if (words.size() != 5) {
            continue;  
        }
        
        record.num = stoi(words[0]);  //в число 
        strncpy(record.taxNum, words[1].c_str(), 9); //ограничить длину, си строка
        record.taxNum[9] = '\0';
        strncpy(record.name, words[2].c_str(), 14);
        record.name[14] = '\0'; //чтобы лишние на брал
        strncpy(record.time, words[3].c_str(), 5);
        record.time[5] = '\0';
        record.garage = (words[4] == "1");

        binaryFile.write(reinterpret_cast<char*>(&record), sizeof(record));
    }

    textFile.close();
    binaryFile.close();
}

int binaryToText(const string& binaryFilename, const string& textFilename) {
    ifstream binaryFile(binaryFilename, ios::binary);
    ofstream textFile(textFilename);

    if (!binaryFile.is_open()) {  
        return -1;
    }

    if (!textFile.is_open()) {
        return -1;
    }



    TaxiRecord record;

    while (binaryFile.read(reinterpret_cast<char*>(&record), sizeof(TaxiRecord))) { //в структуру
        textFile << record.num << " "
            << record.taxNum << " "
            << record.name << " "
            << record.time << " "
            << (record.garage ? "1" : "0") << endl;
    }

    binaryFile.close();
    textFile.close();
    return 0;
}


int displayBin(const string& binaryFilename) { //текстом
    ifstream binaryFile(binaryFilename, ios::binary);


    if (!CheckIfOpen(binaryFilename)) {
        return 0;
    }

    TaxiRecord record;
    int count = -1;

    cout << "\n\t   Все записи двоичного файла   \t " << endl; //выравнивание
    cout << "№\tГосномер\tФамилия\t\tВремя\tВ гараже" << endl; 

    while (binaryFile.read(reinterpret_cast<char*>(&record), sizeof(TaxiRecord))) {
        cout << record.num << "\t"
            << record.taxNum << "\t\t"
            << record.name << "\t"
            << record.time << "\t"
            << (record.garage ? "Да" : "Нет") << endl;
    }
    binaryFile.close();
    return 1;

}


int displayBin2(const string& binaryFilename) {//бинарно 
    ifstream binaryFile(binaryFilename, ios::binary);

    if (!CheckIfOpen(binaryFilename)) {
        return -1;
    }

    TaxiRecord record;
    int recordNum = 0;


    while (binaryFile.read(reinterpret_cast<char*>(&record), sizeof(TaxiRecord))) {


        unsigned char* bytes = reinterpret_cast<unsigned char*>(&record); // ко всем в структуре

        for (int i = 0; i < sizeof(TaxiRecord); i++) {
            printf("%02X ", bytes[i]); //заполнить нулями слева, 2 байта, Заглавные
            if ((i + 1) % 16 == 0) {
                cout << endl;  //по 16 бай
                }
        }
        cout << endl;
    }
    binaryFile.close();
    return 0;
}


TaxiRecord* getRecordByNumber(const string& binaryFilename, int recordNumber) {
    ifstream binaryFile(binaryFilename, ios::binary);

    if (!binaryFile.is_open()) {  
        return nullptr;
    }

    binaryFile.seekg(recordNumber * sizeof(TaxiRecord)); //для чтения g начинаем с 2*колво байт в запсии

    TaxiRecord* record = new TaxiRecord(); //удаление вручную
    if (binaryFile.read(reinterpret_cast<char*>(record), sizeof(TaxiRecord))) {
        binaryFile.close();
        return record;
    }
    else {
        binaryFile.close();
        delete record;
        return nullptr;
    }
}

int deleteRecordByKey(const string& binaryFilename, int key) {
    fstream binaryFile(binaryFilename, ios::binary | ios::in | ios::out);

    if (!binaryFile.is_open()) {
        return 0;
    }

    binaryFile.seekg(0, ios::end); //в конец
    streampos fileSize = binaryFile.tellg(); //tellq здесь - позиция конца = размер 
    int recordCount = fileSize / sizeof(TaxiRecord);

    if (recordCount == 0) {
        binaryFile.close();
        return -1;
    }

    int foundIndex = -1;
    TaxiRecord record;

    for (int i = 0; i < recordCount; i++) { //по записям
        binaryFile.seekg(i * sizeof(TaxiRecord)); //перебираем их
        binaryFile.read(reinterpret_cast<char*>(&record), sizeof(TaxiRecord)); //в структуру

        if (record.num == key) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        binaryFile.close();
        return -1;
    }

    if (foundIndex != recordCount - 1) { //если удаленная запись не последняя
        binaryFile.seekg((recordCount - 1) * sizeof(TaxiRecord)); //перешли к последней
        binaryFile.read(reinterpret_cast<char*>(&record), sizeof(TaxiRecord));  //записали последнюю

        binaryFile.seekp(foundIndex * sizeof(TaxiRecord)); //к удаляемой записи
        binaryFile.write(reinterpret_cast<char*>(&record), sizeof(TaxiRecord)); //записали на ее место последнюю
    }
    binaryFile.close(); 
   

    int fileHandle = _open(binaryFilename.c_str(), _O_RDWR | _O_BINARY);
    if (fileHandle == -1) {
        return -3;
    }
    int result = _chsize(fileHandle, (recordCount - 1) * sizeof(TaxiRecord));
    _close(fileHandle);

    if (result != 0) {
        return -3; 
    }
    return foundIndex;
}



int createGarageList(const string& sourceBinaryFilename, const string& garageBinaryFilename) {
    ifstream sourceFile(sourceBinaryFilename, ios::binary); //бинарный
    ofstream garageFile(garageBinaryFilename, ios::binary);

    if (!sourceFile.is_open()) {
        return 0;
    }

    if (!garageFile.is_open()) {
 
        return 1;
    }

    TaxiRecord record;
    int count = 0;
    while (sourceFile.read(reinterpret_cast<char*>(&record), sizeof(TaxiRecord))) { //пока можно читать
        if (record.garage) {
            garageFile.write(reinterpret_cast<char*>(&record), sizeof(TaxiRecord));
            count++;
        }
    }

    sourceFile.close();
    garageFile.close();
    return count;

}


int updateCarDeparture(const string& binaryFilename, int carNumber) {
    fstream binaryFile(binaryFilename, ios::binary | ios::in | ios::out);

    if (!binaryFile.is_open()) {
        return 0;
    }

    TaxiRecord record;
    bool found = false;

    while (binaryFile.read(reinterpret_cast<char*>(&record), sizeof(TaxiRecord))) {
        if (record.num == carNumber) {
            if (!record.garage) {
                binaryFile.close();
                return -1;
            }

            // машина выехала
            record.garage = false;

            binaryFile.seekp(-static_cast<int>(sizeof(TaxiRecord)), ios::cur);
            binaryFile.write(reinterpret_cast<char*>(&record), sizeof(TaxiRecord));

            found = 1;
            break;
        }
    }
    binaryFile.close();

    if (found) {
        
        return 2;
    }
    else {
        return 3;
    }
}

int main() {
    setlocale(0, "");

    string textFilename, binaryFilename = "taxi_data.bin";
    string garageFilename = "garage_list.bin";
    int choice;

    cout << "Введите имя текстового файла: ";
    cin >> textFilename;

    do {
        cout << "1. Содержимое текстового файла" << endl;
        cout << "2. Текстовый файл в двоичный" << endl;
        cout << "3. Содержимое двоичного файла" << endl;
        cout << "4. Показать двоичный файл в бинарном формате " << endl;
        cout << "5. Найти запись по номеру" << endl;
        cout << "6. Удалить запись по ключу" << endl;
        cout << "7. Список машин в гараже" << endl;
        cout << "8. Обновить сведения о выезде машины" << endl;
        cout << "9. Конвертировать двоичный файл в текстовый" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите операци: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            if (CheckIfOpen(textFilename)) {
                cout << "\nСодержимое текстового файла:\n";
                displayFile(textFilename);
            }
            else {
                cout << "Текстовый файл не найден." << endl;
            }
            break;
        }

        case 2: {
            textToBinary(textFilename, binaryFilename);
            cout << "Текстовый файл конвертирован в двоичный: " << binaryFilename << endl;
            break;
        }

        case 3: {
            if (displayBin(binaryFilename) == 0) {
                cout << "Двоичный файл не найден или пуст." << endl;
            }
            break;
        }

        case 4: {
            if (displayBin2(binaryFilename) == -1) {
                cout << "Двоичный файл не найден." << endl;
            }
            break;
        }

        case 5: {
            int recordNum;
            cout << "Введите номер записи: ";
            cin >> recordNum;

            TaxiRecord* record = getRecordByNumber(binaryFilename, recordNum);
            if (record != nullptr) {
                cout << "Найдена запись: " << endl;
                cout << "Номер: " << record->num << endl;
                cout << "Госномер: " << record->taxNum << endl;
                cout << "Фамилия: " << record->name << endl;
                cout << "Время: " << record->time << endl;
                cout << "В гараже: " << (record->garage ? "Да" : "Нет") << endl;
                delete record;
            }
            else {
                cout << "Запись не найдена." << endl;
            }
            break;
        }

        case 6: {
            int key;
            cout << "Введите ключ для удаления: ";
            cin >> key;

            int result = deleteRecordByKey(binaryFilename, key);
            if (result >= 0) {
                cout << "Запись с ключом " << key << " удалена." << endl;
            }
            else if (result == -1) {
                cout << "Запись с ключом " << key << " не найдена." << endl;
            }
            else {
                cout << "Ошибка при удалении записи." << endl;
            }
            break;
        }

        case 7: {
            int count = createGarageList(binaryFilename, garageFilename);

            if (count == 0) {
                cout << "Исходный файл не найден." << endl;
            }
            else if (count == 1) {
                cout << "Ошибка создания файла гаража." << endl;
            }
            else {
                cout << "Сформирован список машин в гараже. Найдено " << count << " машин." << endl;
                cout << "Содержимое файла гаража:" << endl;
                displayBin(garageFilename);
            }
            break;
        }

        case 8: {
            int carNumber;
            cout << "Введите номер машины для отметки о выезде: ";
            cin >> carNumber;

            int result = updateCarDeparture(binaryFilename, carNumber);
            if (result == 0) {
                cout << "Файл не найден." << endl;
            }
            else if (result == -1) {
                cout << "Машина уже выехала из гаража." << endl;
            }
            else if (result == 2) {
                cout << "Сведения о выезде машины обновлены." << endl;
            }
            else {
                cout << "Машина с номером " << carNumber << " не найдена." << endl;
            }
            break;
        }

        case 9: {
            string outputTextFilename = "converted_" + textFilename;
            if (binaryToText(binaryFilename, outputTextFilename) == 0) {
                cout << "Двоичный файл конвертирован в текстовый: " << outputTextFilename << endl;
            }
            else {
                cout << "Ошибка конвертации." << endl;
            }
            break;
        }

        case 0: {
            cout << "Выход из программы." << endl;
            break;
        }

        default: {
            cout << "Неверный выбор. Попробуйте снова." << endl;
            break;
        }
        }

    } while (choice != 0);

    return 0;
}