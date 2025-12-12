// Подключаем необходимые библиотеки
#include <iostream>      // Для ввода-вывода
#include <fstream>       // Для работы с файлами
#include <vector>        // Для использования vector
#include <list>          // Для использования list
#include <memory>        // Для умных указателей (shared_ptr)
#include <algorithm>     // Для алгоритмов STL (sort, max_element и т.д.)
#include <sstream>       // Для работы со строковыми потоками
#include <iomanip>       // Для форматирования вывода
#include <map>           // Для использования map
#include <numeric>       // Для accumulate (хотя в этом варианте не используется)

using namespace std;     // Используем стандартное пространство имен

// Базовый класс ElectronicDevice
class ElectronicDevice {
protected:
    string brand;        // Бренд устройства
    string model;        // Модель устройства
    double price;        // Цена устройства
    vector<string> apps; // Композиция: список установленных приложений

public:
    // Конструктор с параметрами по умолчанию
    ElectronicDevice(const string& b = "", const string& m = "", double p = 0.0)
        : brand(b), model(m), price(p) {}  // Инициализация полей

    // Виртуальный деструктор для корректного удаления объектов
    virtual ~ElectronicDevice() = default;

    // Виртуальный метод для вывода информации об устройстве
    virtual void display() const {
        cout << "Бренд: " << brand << ", Модель: " << model
             << ", Цена: $" << price << "\nПриложения: ";
        // Выводим все приложения через пробел
        for (const auto& app : apps) cout << app << " ";
        cout << endl;
    }

    // Виртуальный метод для сохранения в файл
    virtual void saveToFile(ofstream& file) const {
        file << brand << ";" << model << ";" << price;
        file << ";";
        // Сохраняем приложения через разделитель "|"
        for (size_t i = 0; i < apps.size(); ++i) {
            file << apps[i];
            if (i != apps.size() - 1) file << "|";
        }
    }

    // Виртуальный метод для загрузки из файла
    virtual void loadFromFile(istringstream& iss) {
        string appsStr;  // Строка со списком приложений
        // Читаем данные до разделителя ";"
        getline(iss, brand, ';');
        getline(iss, model, ';');
        iss >> price;     // Читаем цену
        iss.ignore();     // Пропускаем разделитель
        getline(iss, appsStr);  // Читаем строку с приложениями

        apps.clear();  // Очищаем текущий список приложений
        stringstream appsStream(appsStr);  // Создаем поток из строки
        string app;
        // Разделяем приложения по разделителю "|"
        while (getline(appsStream, app, '|')) {
            if (!app.empty()) apps.push_back(app);  // Добавляем непустое приложение
        }
    }

    // Метод для добавления приложения
    void addApp(const string& app) {
        apps.push_back(app);
    }

    // Сеттеры для изменения полей
    void setPrice(double p) { price = p; }
    void setModel(const string& m) { model = m; }

    // Геттеры для получения значений полей
    double getPrice() const { return price; }
    string getBrand() const { return brand; }
    string getModel() const { return model; }
    const vector<string>& getApps() const { return apps; }

    // Чисто виртуальные методы (делаем класс абстрактным)
    virtual string getType() const = 0;      // Возвращает тип устройства
    virtual string getSpecific() const = 0;  // Возвращает специфичные параметры
};

// Производный класс Smartphone
class Smartphone : public ElectronicDevice {
    string os;     // Операционная система
    int memory;    // Объем памяти в GB

public:
    // Конструктор с вызовом конструктора базового класса
    Smartphone(const string& b = "", const string& m = "", double p = 0.0,
               const string& o = "", int mem = 0)
        : ElectronicDevice(b, m, p), os(o), memory(mem) {}

    // Переопределение метода display()
    void display() const override {
        cout << "[Смартфон] ";
        ElectronicDevice::display();  // Вызываем метод базового класса
        cout << "ОС: " << os << ", Память: " << memory << "GB\n";
    }

    // Переопределение метода saveToFile()
    void saveToFile(ofstream& file) const override {
        file << "Smartphone;";  // Записываем тип устройства
        ElectronicDevice::saveToFile(file);  // Сохраняем базовые данные
        file << ";" << os << "-" << memory << "GB";  // Сохраняем специфичные данные
    }

    // Переопределение метода loadFromFile()
    void loadFromFile(istringstream& iss) override {
        ElectronicDevice::loadFromFile(iss);  // Загружаем базовые данные
        string spec;  // Строка со специфичными данными
        getline(iss, spec);  // Читаем специфичные данные

        // Разделяем строку по символу "-"
        size_t dashPos = spec.find('-');
        if (dashPos != string::npos) {
            os = spec.substr(0, dashPos);  // Часть до "-" - ОС
            string memStr = spec.substr(dashPos + 1);  // Часть после "-" - память
            memory = stoi(memStr);  // Преобразуем строку в число
        }
    }

    // Геттеры для специфичных полей
    int getMemory() const { return memory; }
    string getOS() const { return os; }
    string getType() const override { return "Smartphone"; }
    string getSpecific() const override { return os + "-" + to_string(memory) + "GB"; }
};

// Производный класс Laptop
class Laptop : public ElectronicDevice {
    double screenSize;  // Размер экрана в дюймах
    int battery;        // Емкость батареи в Wh

public:
    // Конструктор
    Laptop(const string& b = "", const string& m = "", double p = 0.0,
           double screen = 0.0, int bat = 0)
        : ElectronicDevice(b, m, p), screenSize(screen), battery(bat) {}

    // Переопределение метода display()
    void display() const override {
        cout << "[Ноутбук] ";
        ElectronicDevice::display();
        cout << "Экран: " << screenSize << "\", Батарея: " << battery << "Wh\n";
    }

    // Переопределение метода saveToFile()
    void saveToFile(ofstream& file) const override {
        file << "Laptop;";  // Записываем тип устройства
        ElectronicDevice::saveToFile(file);
        // Сохраняем специфичные данные с форматированием
        file << ";" << fixed << setprecision(1) << screenSize << "-" << battery << "Wh";
    }

    // Переопределение метода loadFromFile()
    void loadFromFile(istringstream& iss) override {
        ElectronicDevice::loadFromFile(iss);
        string spec;
        getline(iss, spec);

        size_t dashPos = spec.find('-');
        if (dashPos != string::npos) {
            screenSize = stod(spec.substr(0, dashPos));  // Преобразуем в double
            string batStr = spec.substr(dashPos + 1);
            battery = stoi(batStr);  // Преобразуем в int
        }
    }

    // Геттеры для специфичных полей
    double getScreenSize() const { return screenSize; }
    int getBattery() const { return battery; }
    string getType() const override { return "Laptop"; }
    string getSpecific() const override {
        return to_string(screenSize) + "-" + to_string(battery) + "Wh";
    }
};

// Класс для управления устройствами
class DeviceManager {
private:
    list<shared_ptr<ElectronicDevice>> devices;  // Контейнер для хранения устройств

public:
    // Метод для загрузки данных из файла
    void loadFromFile(const string& filename) {
        ifstream file(filename);  // Открываем файл для чтения
        if (!file) {
            cerr << "Ошибка открытия файла!\n";
            return;
        }

        devices.clear();  // Очищаем текущий список устройств
        string line;      // Переменная для хранения строки файла

        // Читаем файл построчно
        while (getline(file, line)) {
            if (line.empty()) continue;  // Пропускаем пустые строки

            istringstream iss(line);  // Создаем поток из строки
            string type;              // Тип устройства
            getline(iss, type, ';');  // Читаем тип до первого разделителя

            shared_ptr<ElectronicDevice> device;  // Умный указатель на устройство

            // Создаем объект в зависимости от типа
            if (type == "Smartphone") {
                device = make_shared<Smartphone>();
            } else if (type == "Laptop") {
                device = make_shared<Laptop>();
            } else {
                continue;  // Пропускаем неизвестные типы
            }

            device->loadFromFile(iss);  // Загружаем данные в объект
            devices.push_back(device);  // Добавляем в контейнер
        }

        cout << "Загружено " << devices.size() << " устройств\n";
    }

    // Метод для сохранения данных в файл
    void saveToFile(const string& filename) {
        ofstream file(filename);  // Открываем файл для записи
        if (!file) {
            cerr << "Ошибка сохранения файла!\n";
            return;
        }

        // Сохраняем каждое устройство
        for (const auto& device : devices) {
            device->saveToFile(file);
            file << "\n";  // Разделяем строки
        }

        cout << "Сохранено " << devices.size() << " устройств\n";
    }

    // Метод для вывода всех устройств
    void displayAll() {
        cout << "\n=== Все устройства ===\n";
        for (const auto& device : devices) {
            device->display();  // Вызываем виртуальный метод
            cout << "-------------------\n";
        }
    }

    // Метод для добавления нового устройства
    void addDevice() {
        cout << "\nТип устройства (1 - Смартфон, 2 - Ноутбук): ";
        int type;
        cin >> type;
        cin.ignore();  // Очищаем буфер после cin

        string brand, model, os;
        double price, screen;
        int memory, battery;

        // Ввод общих данных
        cout << "Бренд: "; getline(cin, brand);
        cout << "Модель: "; getline(cin, model);
        cout << "Цена: $"; cin >> price;
        cin.ignore();

        shared_ptr<ElectronicDevice> device;

        // Ввод специфичных данных в зависимости от типа
        if (type == 1) {
            cout << "ОС: "; getline(cin, os);
            cout << "Память (GB): "; cin >> memory;
            device = make_shared<Smartphone>(brand, model, price, os, memory);
        } else {
            cout << "Размер экрана (дюймы): "; cin >> screen;
            cout << "Батарея (Wh): "; cin >> battery;
            device = make_shared<Laptop>(brand, model, price, screen, battery);
        }

        // Ввод приложений
        cout << "Количество приложений: ";
        int appCount;
        cin >> appCount;
        cin.ignore();

        for (int i = 0; i < appCount; ++i) {
            string app;
            cout << "Приложение " << i + 1 << ": ";
            getline(cin, app);
            device->addApp(app);
        }

        devices.push_back(device);
        cout << "Устройство добавлено!\n";
    }

    // Метод для редактирования устройства
    void editDevice() {
        displayAll();  // Показываем все устройства
        cout << "\nВведите номер устройства для редактирования: ";
        int index;
        cin >> index;
        cin.ignore();

        auto it = devices.begin();  // Итератор на начало списка
        advance(it, index - 1);     // Перемещаем итератор на нужную позицию

        if (it == devices.end()) {  // Проверяем корректность номера
            cout << "Неверный номер!\n";
            return;
        }

        // Редактирование общих полей
        cout << "Новая модель: ";
        string model;
        getline(cin, model);
        (*it)->setModel(model);

        cout << "Новая цена: $";
        double price;
        cin >> price;
        (*it)->setPrice(price);

        // Добавление приложения
        cout << "Добавить приложение? (y/n): ";
        char choice;
        cin >> choice;
        cin.ignore();

        if (choice == 'y') {
            cout << "Название приложения: ";
            string app;
            getline(cin, app);
            (*it)->addApp(app);
        }

        cout << "Устройство обновлено!\n";
    }

    // Метод для удаления устройства
    void deleteDevice() {
        displayAll();
        cout << "\nВведите номер устройства для удаления: ";
        int index;
        cin >> index;

        auto it = devices.begin();
        advance(it, index - 1);

        if (it == devices.end()) {
            cout << "Неверный номер!\n";
            return;
        }

        devices.erase(it);  // Удаляем устройство из списка
        cout << "Устройство удалено!\n";
    }

    // Лямбда-функция: поиск смартфона с максимальной памятью
    void findSmartphoneWithMaxMemory() {
        // Используем max_element с лямбда-функцией
        auto result = max_element(devices.begin(), devices.end(),
            [](const shared_ptr<ElectronicDevice>& a, const shared_ptr<ElectronicDevice>& b) {
                // Приводим к типу Smartphone
                auto phoneA = dynamic_pointer_cast<Smartphone>(a);
                auto phoneB = dynamic_pointer_cast<Smartphone>(b);
                // Получаем память или 0, если это не смартфон
                int memA = (phoneA) ? phoneA->getMemory() : 0;
                int memB = (phoneB) ? phoneB->getMemory() : 0;
                return memA < memB;  // Сравниваем по памяти
            });

        // Выводим результат
        if (result != devices.end()) {
            auto phone = dynamic_pointer_cast<Smartphone>(*result);
            if (phone) {
                cout << "\nСмартфон с максимальной памятью:\n";
                phone->display();
            }
        }
    }

    // Лямбда-функция: подсчет ноутбуков с экраном > 15 дюймов
    void countLaptopsWithLargeScreen() {
        // Используем count_if с лямбда-функцией
        int count = count_if(devices.begin(), devices.end(),
            [](const shared_ptr<ElectronicDevice>& d) {
                auto laptop = dynamic_pointer_cast<Laptop>(d);
                // Проверяем, является ли объект ноутбуком и размер экрана > 15
                return laptop && laptop->getScreenSize() > 15.0;
            });

        cout << "\nНоутбуков с экраном > 15 дюймов: " << count << endl;
    }

    // Лямбда-функция: сортировка по цене
    void sortByPrice() {
        // Используем sort с лямбда-функцией
        devices.sort([](const shared_ptr<ElectronicDevice>& a,
                        const shared_ptr<ElectronicDevice>& b) {
            return a->getPrice() < b->getPrice();  // Сортировка по возрастанию цены
        });
        cout << "\nУстройства отсортированы по цене\n";
    }

    // Лямбда-функция: фильтрация по цене
    void filterByPrice(double minPrice) {
        cout << "\nУстройства дороже $" << minPrice << ":\n";
        vector<shared_ptr<ElectronicDevice>> filtered;  // Временный вектор

        // Используем copy_if с лямбда-функцией
        copy_if(devices.begin(), devices.end(), back_inserter(filtered),
            [minPrice](const shared_ptr<ElectronicDevice>& d) {
                return d->getPrice() > minPrice;  // Условие фильтрации
            });

        // Выводим отфильтрованные устройства
        for (const auto& d : filtered) {
            d->display();
            cout << "---\n";
        }
    }

    // Лямбда-функция: сортировка по бренду и цене
    void sortByBrandAndPrice() {
        devices.sort([](const shared_ptr<ElectronicDevice>& a,
                        const shared_ptr<ElectronicDevice>& b) {
            // Сначала сравниваем по бренду
            if (a->getBrand() != b->getBrand())
                return a->getBrand() < b->getBrand();  // По алфавиту
            // Если бренды одинаковые - по цене (по убыванию)
            return a->getPrice() > b->getPrice();
        });
        cout << "\nУстройства отсортированы по бренду и цене\n";
    }

    // Поиск устройств по приложению
    void searchByApp(const string& appName) {
        cout << "\nУстройства с приложением \"" << appName << "\":\n";
        for (const auto& device : devices) {
            const auto& apps = device->getApps();
            // Используем find для поиска приложения в списке
            if (find(apps.begin(), apps.end(), appName) != apps.end()) {
                device->display();
                cout << "---\n";
            }
        }
    }

    // Основное меню программы
    void showMenu() {
        int choice;
        do {
            cout << "\n======== МЕНЮ ========\n"
                 << "1. Загрузить из файла\n"
                 << "2. Вывести все устройства\n"
                 << "3. Добавить устройство\n"
                 << "4. Редактировать устройство\n"
                 << "5. Удалить устройство\n"
                 << "6. Найти смартфон с макс. памятью\n"
                 << "7. Количество ноутбуков с экраном >15\"\n"
                 << "8. Сортировать по цене\n"
                 << "9. Фильтр по цене\n"
                 << "10. Сортировать по бренду и цене\n"
                 << "11. Поиск по приложению\n"
                 << "12. Сохранить в файл\n"
                 << "0. Выход\n"
                 << "Выбор: ";
            cin >> choice;
            cin.ignore();  // Очищаем буфер

            // Обработка выбора пользователя
            switch (choice) {
                case 1: loadFromFile("devices.txt"); break;
                case 2: displayAll(); break;
                case 3: addDevice(); break;
                case 4: editDevice(); break;
                case 5: deleteDevice(); break;
                case 6: findSmartphoneWithMaxMemory(); break;
                case 7: countLaptopsWithLargeScreen(); break;
                case 8: sortByPrice(); break;
                case 9: {
                    double price;
                    cout << "Минимальная цена: $";
                    cin >> price;
                    filterByPrice(price);
                    break;
                }
                case 10: sortByBrandAndPrice(); break;
                case 11: {
                    string app;
                    cout << "Название приложения: ";
                    getline(cin, app);
                    searchByApp(app);
                    break;
                }
                case 12: saveToFile("devices.txt"); break;
                case 0: cout << "Выход...\n"; break;
                default: cout << "Неверный выбор!\n";
            }
        } while (choice != 0);  // Цикл до выбора "Выход"
    }
};

// Главная функция программы
int main() {
    DeviceManager manager;  // Создаем менеджер устройств
    manager.showMenu();     // Запускаем меню
    return 0;               // Завершение программы
}