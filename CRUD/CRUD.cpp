#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <memory>
#include <sstream>
#include <iomanip>
#include <functional>
#include <random>
#include <conio.h>

using namespace std;

// Функция для скрытия пароля при вводе
string getPassword() {
    string password;
    char ch;
    while ((ch = _getch()) != '\r') {
        if (ch == '\b') {
            if (!password.empty()) {
                cout << "\b \b";
                password.pop_back();
            }
        }
        else {
            password.push_back(ch);
            cout << '*';
        }
    }
    cout << endl;
    return password;
}

// Пространство имен для утилит
namespace Utils {
    string toLower(const string& str) {
        string result = str;
        transform(result.begin(), result.end(), result.begin(), ::tolower);
        return result;
    }

    bool isValidPassword(const string& password) {
        if (password.length() != 6) return false;

        bool hasUpper = false, hasLower = false, hasDigit = false;
        for (char c : password) {
            if (isupper(c)) hasUpper = true;
            else if (islower(c)) hasLower = true;
            else if (isdigit(c)) hasDigit = true;
        }

        return hasUpper && hasLower && hasDigit;
    }

    size_t hashPassword(const string& password) {
        return hash<string>{}(password);
    }

    int generateId() {
        static random_device rd;
        static mt19937 gen(rd());
        static uniform_int_distribution<> dis(1000, 9999);
        return dis(gen);
    }

    // Функция для безопасного ввода числа
    int getValidInput() {
        int input;
        while (!(cin >> input)) {
            cout << "Неверный ввод! Пожалуйста, введите число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        return input;
    }

    // Функция для безопасного ввода double
    double getValidDoubleInput() {
        double input;
        while (!(cin >> input)) {
            cout << "Неверный ввод! Пожалуйста, введите число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        return input;
    }
}

// Базовый абстрактный класс пользователя
class User {
protected:
    string login;
    size_t passwordHash;
    string role;

public:
    User(const string& l, const string& p, const string& r) : login(l), role(r) {
        passwordHash = Utils::hashPassword(p);
    }

    virtual ~User() = default;

    string getLogin() const { return login; }
    string getRole() const { return role; }
    size_t getPasswordHash() const { return passwordHash; }

    virtual void displayInfo() const = 0;
    virtual string getType() const = 0;

    friend ostream& operator<<(ostream& os, const User& user);
};

ostream& operator<<(ostream& os, const User& user) {
    os << "Логин: " << user.login << ", Роль: " << user.role;
    return os;
}

class Admin : public User {
public:
    Admin() : User("admin", "Admin123", "admin") {}

    void displayInfo() const override {
        cout << "Администратор: " << login << endl;
    }

    string getType() const override { return "Admin"; }
};

class Client : public User {
private:
    string name;
    string surname;
    string address;
    string phone;
    bool approved;

public:
    Client(const string& l, const string& p, const string& n, const string& s,
        const string& addr = "", const string& ph = "")
        : User(l, p, "client"), name(n), surname(s), address(addr), phone(ph), approved(false) {
    }

    string getName() const { return name; }
    string getSurname() const { return surname; }
    string getAddress() const { return address; }
    string getPhone() const { return phone; }
    bool isApproved() const { return approved; }

    void approve() { approved = true; }
    void setAddress(const string& addr) { address = addr; }
    void setPhone(const string& ph) { phone = ph; }
    void setName(const string& n) { name = n; }
    void setSurname(const string& s) { surname = s; }

    void displayInfo() const override {
        cout << "Клиент: " << name << " " << surname << " (" << login << ") - "
            << (approved ? "Одобрен" : "Ожидает одобрения") << endl;
    }

    string getType() const override { return "Client"; }

    friend ostream& operator<<(ostream& os, const Client& client);
};

ostream& operator<<(ostream& os, const Client& client) {
    os << static_cast<const User&>(client) << ", Имя: " << client.name
        << ", Фамилия: " << client.surname << ", Адрес: " << client.address
        << ", Телефон: " << client.phone
        << ", Статус: " << (client.approved ? "Одобрен" : "Не одобрен");
    return os;
}

class Dish {
private:
    int id;
    string name;
    string description;
    double price;

public:
    Dish(int i, const string& n, const string& desc, double p)
        : id(i), name(n), description(desc), price(p) {
    }

    int getId() const { return id; }
    string getName() const { return name; }
    string getDescription() const { return description; }
    double getPrice() const { return price; }

    void setName(const string& n) { name = n; }
    void setDescription(const string& desc) { description = desc; }
    void setPrice(double p) { price = p; }

    friend ostream& operator<<(ostream& os, const Dish& dish);
};

ostream& operator<<(ostream& os, const Dish& dish) {
    os << dish.id << " | " << setw(20) << left << dish.name
        << " | " << setw(30) << left << dish.description
        << " | " << setw(10) << right << dish.price << " руб.";
    return os;
}

class Courier {
private:
    int id;
    string name;
    string surname;
    string status; // "свободен" или "в пути"

public:
    Courier(int i, const string& n, const string& s)
        : id(i), name(n), surname(s), status("свободен") {
    }

    int getId() const { return id; }
    string getName() const { return name; }
    string getSurname() const { return surname; }
    string getStatus() const { return status; }

    void setStatus(const string& s) { status = s; }
    void setName(const string& n) { name = n; }
    void setSurname(const string& s) { surname = s; }

    friend ostream& operator<<(ostream& os, const Courier& courier);
};

ostream& operator<<(ostream& os, const Courier& courier) {
    os << courier.id << " | " << setw(15) << left << courier.name
        << " | " << setw(15) << left << courier.surname
        << " | " << setw(10) << left << courier.status;
    return os;
}

class Order {
private:
    int id;
    shared_ptr<Client> client;
    vector<shared_ptr<Dish>> dishes;
    string status; // "ожидает назначения", "в пути", "доставлен"
    shared_ptr<Courier> courier;
    string address;
    string phone;
    double totalPrice;

public:
    Order(int i, shared_ptr<Client> c, const string& addr, const string& ph)
        : id(i), client(c), status("ожидает назначения"), address(addr), phone(ph), totalPrice(0) {
    }

    int getId() const { return id; }
    shared_ptr<Client> getClient() const { return client; }
    string getStatus() const { return status; }
    shared_ptr<Courier> getCourier() const { return courier; }
    double getTotalPrice() const { return totalPrice; }
    const vector<shared_ptr<Dish>>& getDishes() const { return dishes; }
    string getAddress() const { return address; }
    string getPhone() const { return phone; }

    void addDish(shared_ptr<Dish> dish) {
        dishes.push_back(dish);
        totalPrice += dish->getPrice();
    }

    void setCourier(shared_ptr<Courier> c) {
        courier = c;
        status = "в пути";
        if (c) c->setStatus("в пути");
    }

    void completeOrder() {
        status = "доставлен";
        if (courier) courier->setStatus("свободен");
    }

    friend ostream& operator<<(ostream& os, const Order& order);
};

ostream& operator<<(ostream& os, const Order& order) {
    os << order.id << " | " << setw(20) << left << order.client->getName() + " " + order.client->getSurname()
        << " | " << setw(30) << left << order.address
        << " | " << setw(15) << left << order.phone
        << " | " << setw(20) << left << order.status
        << " | " << setw(10) << right << order.totalPrice << " руб.";
    return os;
}

// Шаблонный класс для управления данными
template<typename T>
class DataManager {
private:
    vector<shared_ptr<T>> items;

public:
    void addItem(shared_ptr<T> item) {
        items.push_back(item);
    }

    void removeItem(int id) {
        auto it = remove_if(items.begin(), items.end(),
            [id](const shared_ptr<T>& item) {
                if constexpr (is_same_v<T, Client>) {
                    auto client = dynamic_pointer_cast<Client>(item);
                    return client && client->getLogin() == to_string(id);
                }
                else if constexpr (is_same_v<T, Dish>) {
                    auto dish = dynamic_pointer_cast<Dish>(item);
                    return dish && dish->getId() == id;
                }
                else if constexpr (is_same_v<T, Courier>) {
                    auto courier = dynamic_pointer_cast<Courier>(item);
                    return courier && courier->getId() == id;
                }
                else if constexpr (is_same_v<T, Order>) {
                    auto order = dynamic_pointer_cast<Order>(item);
                    return order && order->getId() == id;
                }
                return false;
            });

        if (it != items.end()) {
            items.erase(it, items.end());
        }
    }

    shared_ptr<T> getItem(int id) {
        for (const auto& item : items) {
            if constexpr (is_same_v<T, Client>) {
                auto client = dynamic_pointer_cast<Client>(item);
                if (client && client->getLogin() == to_string(id))
                    return item;
            }
            else if constexpr (is_same_v<T, Dish>) {
                auto dish = dynamic_pointer_cast<Dish>(item);
                if (dish && dish->getId() == id)
                    return item;
            }
            else if constexpr (is_same_v<T, Courier>) {
                auto courier = dynamic_pointer_cast<Courier>(item);
                if (courier && courier->getId() == id)
                    return item;
            }
            else if constexpr (is_same_v<T, Order>) {
                auto order = dynamic_pointer_cast<Order>(item);
                if (order && order->getId() == id)
                    return item;
            }
        }
        return nullptr;
    }

    vector<shared_ptr<T>> getAllItems() const {
        return items;
    }

    void displayAll() const {
        if (items.empty()) {
            cout << "Данных пока нет!" << endl;
            return;
        }

        for (const auto& item : items) {
            cout << *item << endl;
        }
    }

    bool isEmpty() const {
        return items.empty();
    }

    size_t size() const {
        return items.size();
    }
};

// Класс для управления приложением
class RestaurantApp {
private:
    shared_ptr<Admin> admin;
    shared_ptr<User> currentUser;
    DataManager<Client> clientManager;
    DataManager<Dish> dishManager;
    DataManager<Courier> courierManager;
    DataManager<Order> orderManager;
    map<string, size_t> passwordStorage;

    void loadData();
    void saveData();
    bool adminLogin();
    bool clientLogin();

    // Вспомогательные методы для табличного вывода
    void displayClientsTable();
    void displayDishesTable();
    void displayCouriersTable();
    void displayOrdersTable();
    void displayClientOrdersTable();
    void displayPendingClientsTable();

public:
    RestaurantApp();
    void run();
    void showMainMenu();
    void adminMenu();
    void clientMenu();
    void registerClient();

    // Admin functions
    void viewData();
    void addData();
    void removeData();
    void editData();

    // Client functions
    void viewClientData();
    void makeOrder();
    void checkDelivery();
};

RestaurantApp::RestaurantApp() {
    admin = make_shared<Admin>();
    passwordStorage[admin->getLogin()] = admin->getPasswordHash();
    loadData();
}

void RestaurantApp::loadData() {
    // Загрузка клиентов
    ifstream clientsFile("clients.txt");
    if (clientsFile) {
        string login, name, surname, address, phone, approvedStr;
        while (clientsFile >> login >> name >> surname >> address >> phone >> approvedStr) {
            auto client = make_shared<Client>(login, "", name, surname, address, phone);
            if (approvedStr == "1") client->approve();
            clientManager.addItem(client);
            passwordStorage[login] = Utils::hashPassword("temp123");
        }
    }

    // Загрузка блюд
    ifstream dishesFile("dishes.txt");
    if (dishesFile) {
        int id;
        string name, description;
        double price;
        while (dishesFile >> id >> name >> description >> price) {
            dishManager.addItem(make_shared<Dish>(id, name, description, price));
        }
    }

    // Загрузка курьеров
    ifstream couriersFile("couriers.txt");
    if (couriersFile) {
        int id;
        string name, surname, status;
        while (couriersFile >> id >> name >> surname >> status) {
            auto courier = make_shared<Courier>(id, name, surname);
            courier->setStatus(status);
            courierManager.addItem(courier);
        }
    }
}

void RestaurantApp::saveData() {
    // Сохранение клиентов
    ofstream clientsFile("clients.txt");
    for (const auto& client : clientManager.getAllItems()) {
        auto c = dynamic_pointer_cast<Client>(client);
        if (c) {
            clientsFile << c->getLogin() << " " << c->getName() << " " << c->getSurname() << " "
                << c->getAddress() << " " << c->getPhone() << " "
                << (c->isApproved() ? "1" : "0") << endl;
        }
    }

    // Сохранение блюд
    ofstream dishesFile("dishes.txt");
    for (const auto& dish : dishManager.getAllItems()) {
        auto d = dynamic_pointer_cast<Dish>(dish);
        if (d) {
            dishesFile << d->getId() << " " << d->getName() << " "
                << d->getDescription() << " " << d->getPrice() << endl;
        }
    }

    // Сохранение курьеров
    ofstream couriersFile("couriers.txt");
    for (const auto& courier : courierManager.getAllItems()) {
        auto c = dynamic_pointer_cast<Courier>(courier);
        if (c) {
            couriersFile << c->getId() << " " << c->getName() << " " << c->getSurname() << " "
                << c->getStatus() << endl;
        }
    }
}

// Методы для табличного вывода
void RestaurantApp::displayClientsTable() {
    if (clientManager.isEmpty()) {
        cout << "Данных пока нет!" << endl;
        return;
    }
    cout << "Логин    | Имя           | Фамилия        | Адрес                   | Телефон       | Статус" << endl;
    cout << "---------|---------------|----------------|-------------------------|---------------|--------" << endl;
    clientManager.displayAll();
}

void RestaurantApp::displayDishesTable() {
    if (dishManager.isEmpty()) {
        cout << "Данных пока нет!" << endl;
        return;
    }
    cout << "ID  | Название           | Описание                     | Цена" << endl;
    cout << "----|--------------------|------------------------------|----------" << endl;
    dishManager.displayAll();
}

void RestaurantApp::displayCouriersTable() {
    if (courierManager.isEmpty()) {
        cout << "Данных пока нет!" << endl;
        return;
    }
    cout << "ID  | Имя           | Фамилия        | Статус" << endl;
    cout << "----|---------------|----------------|----------" << endl;
    courierManager.displayAll();
}

void RestaurantApp::displayOrdersTable() {
    if (orderManager.isEmpty()) {
        cout << "Данных пока нет!" << endl;
        return;
    }
    cout << "ID  | Клиент               | Адрес                     | Телефон       | Статус              | Стоимость" << endl;
    cout << "----|----------------------|---------------------------|---------------|---------------------|----------" << endl;
    orderManager.displayAll();
}

void RestaurantApp::displayClientOrdersTable() {
    auto client = dynamic_pointer_cast<Client>(currentUser);
    if (!client) return;

    bool found = false;
    for (const auto& order : orderManager.getAllItems()) {
        auto o = dynamic_pointer_cast<Order>(order);
        if (o && o->getClient()->getLogin() == client->getLogin()) {
            if (!found) {
                cout << "ID  | Адрес                     | Телефон       | Статус              | Стоимость" << endl;
                cout << "----|---------------------------|---------------|---------------------|----------" << endl;
                found = true;
            }
            cout << o->getId() << " | " << setw(25) << left << o->getAddress()
                << " | " << setw(13) << left << o->getPhone()
                << " | " << setw(19) << left << o->getStatus()
                << " | " << setw(8) << right << o->getTotalPrice() << " руб." << endl;
        }
    }

    if (!found) {
        cout << "У вас нет заказов." << endl;
    }
}

void RestaurantApp::displayPendingClientsTable() {
    bool found = false;
    for (const auto& client : clientManager.getAllItems()) {
        auto c = dynamic_pointer_cast<Client>(client);
        if (c && !c->isApproved()) {
            if (!found) {
                cout << "Логин    | Имя           | Фамилия        | Адрес                   | Телефон" << endl;
                cout << "---------|---------------|----------------|-------------------------|----------" << endl;
                found = true;
            }
            cout << c->getLogin() << " | " << setw(13) << left << c->getName()
                << " | " << setw(14) << left << c->getSurname()
                << " | " << setw(23) << left << c->getAddress()
                << " | " << c->getPhone() << endl;
        }
    }

    if (!found) {
        cout << "Нет клиентов для одобрения!" << endl;
    }
}

bool RestaurantApp::adminLogin() {
    string login, password;
    cout << "Введите логин администратора: ";
    cin >> login;
    cout << "Введите пароль: ";
    password = getPassword();

    if (login == admin->getLogin() && Utils::hashPassword(password) == admin->getPasswordHash()) {
        currentUser = admin;
        cout << "Вход выполнен как администратор!" << endl;
        return true;
    }
    else {
        cout << "Неверный логин или пароль администратора!" << endl;
        return false;
    }
}

bool RestaurantApp::clientLogin() {
    string login, password;
    cout << "Введите логин: ";
    cin >> login;
    cout << "Введите пароль: ";
    password = getPassword();

    for (const auto& client : clientManager.getAllItems()) {
        auto c = dynamic_pointer_cast<Client>(client);
        if (c && c->getLogin() == login && c->isApproved()) {
            if (passwordStorage[login] == Utils::hashPassword(password)) {
                currentUser = c;
                cout << "Вход выполнен как клиент!" << endl;
                return true;
            }
        }
    }

    cout << "Неверный логин или пароль, или учетная запись не одобрена!" << endl;
    return false;
}

void RestaurantApp::run() {
    showMainMenu();
    saveData();
}

void RestaurantApp::showMainMenu() {
    int choice;
    do {
        cout << "\n=== Ресторан 'Океан' ===" << endl;
        cout << "1 Войти " << endl;
        cout << "2 Зарегистрироваться как пользователь" << endl;
        cout << "0 Выход" << endl;
        cout << "Ваш выбор: ";

        choice = Utils::getValidInput();

        switch (choice) {
        case 1: {
            int loginChoice;
            do {
                cout << "\n--- Вход в систему ---" << endl;
                cout << "1 Войти как администратор" << endl;
                cout << "2 Войти как пользователь" << endl;
                cout << "0 Назад" << endl;
                cout << "Ваш выбор: ";

                loginChoice = Utils::getValidInput();

                switch (loginChoice) {
                case 1:
                    if (adminLogin()) {
                        adminMenu();
                    }
                    break;
                case 2:
                    if (clientLogin()) {
                        clientMenu();
                    }
                    break;
                case 0:
                    break;
                default:
                    cout << "Неверный выбор! Пожалуйста, выберите 0, 1 или 2." << endl;
                }
            } while (loginChoice != 0);
            break;
        }
        case 2:
            registerClient();
            break;
        case 0:
            cout << "До свидания!" << endl;
            break;
        default:
            cout << "Неверный выбор! Пожалуйста, выберите 0, 1 или 2." << endl;
        }
    } while (choice != 0);
}

void RestaurantApp::registerClient() {
    string login, password, name, surname;

    cout << "Введите логин: ";
    cin >> login;

    // Проверка существующего логина
    for (const auto& client : clientManager.getAllItems()) {
        auto c = dynamic_pointer_cast<Client>(client);
        if (c && c->getLogin() == login) {
            cout << "Логин уже существует!" << endl;
            return;
        }
    }

    // Цикл для ввода корректного пароля
    while (true) {
        cout << "Введите пароль (6 символов, заглавные/строчные буквы и цифры): ";
        password = getPassword();

        if (Utils::isValidPassword(password)) {
            break;
        }
        else {
            cout << "Пароль не соответствует требованиям! Должен содержать 6 символов, включая заглавные и строчные буквы и цифры." << endl;
            cout << "Пожалуйста, попробуйте еще раз." << endl;
        }
    }

    cout << "Введите ваше имя: ";
    cin >> name;
    cout << "Введите вашу фамилию: ";
    cin >> surname;

    auto newClient = make_shared<Client>(login, password, name, surname);
    clientManager.addItem(newClient);
    passwordStorage[login] = Utils::hashPassword(password);
    cout << "Регистрация успешна! Ожидайте одобрения администратора." << endl;
}

void RestaurantApp::adminMenu() {
    int choice;
    do {
        cout << "\n=== Меню администратора ===" << endl;
        cout << "1 Просмотр" << endl;
        cout << "2 Добавление" << endl;
        cout << "3 Удаление" << endl;
        cout << "4 Редактирование" << endl;
        cout << "0 Выход" << endl;
        cout << "Ваш выбор: ";

        choice = Utils::getValidInput();

        switch (choice) {
        case 1: viewData(); break;
        case 2: addData(); break;
        case 3: removeData(); break;
        case 4: editData(); break;
        case 0: cout << "Выход из меню администратора!" << endl; break;
        default: cout << "Неверный выбор! Пожалуйста, выберите число от 0 до 4." << endl;
        }
    } while (choice != 0);
}

void RestaurantApp::viewData() {
    int choice;
    do {
        cout << "\n--- Просмотр ---" << endl;
        cout << "1 всех клиентов" << endl;
        cout << "2 всего меню" << endl;
        cout << "3 всех заказов и их статусы" << endl;
        cout << "4 всех курьеров" << endl;
        cout << "0 Назад" << endl;
        cout << "Ваш выбор: ";

        choice = Utils::getValidInput();

        switch (choice) {
        case 1:
            cout << "\n--- Все клиенты ---" << endl;
            displayClientsTable();
            break;
        case 2:
            cout << "\n--- Все меню ---" << endl;
            displayDishesTable();
            break;
        case 3:
            cout << "\n--- Все заказы ---" << endl;
            displayOrdersTable();
            break;
        case 4:
            cout << "\n--- Все курьеры ---" << endl;
            displayCouriersTable();
            break;
        case 0:
            break;
        default:
            cout << "Неверный выбор! Пожалуйста, выберите число от 0 до 4." << endl;
        }
    } while (choice != 0);
}

void RestaurantApp::addData() {
    int choice;
    do {
        cout << "\n--- Добавление ---" << endl;
        cout << "1 клиента (одобрение регистрации)" << endl;
        cout << "2 блюд в меню" << endl;
        cout << "3 курьера в систему" << endl;
        cout << "0 Назад" << endl;
        cout << "Ваш выбор: ";

        choice = Utils::getValidInput();

        switch (choice) {
        case 1: {
            cout << "\n--- Клиенты ожидающие одобрения ---" << endl;
            displayPendingClientsTable();

            string login;
            cout << "Введите логин клиента для одобрения: ";
            cin >> login;

            bool found = false;
            for (auto& client : clientManager.getAllItems()) {
                auto c = dynamic_pointer_cast<Client>(client);
                if (c && c->getLogin() == login && !c->isApproved()) {
                    c->approve();
                    cout << "Клиент одобрен!" << endl;
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Клиент не найден или уже одобрен!" << endl;
            }
            break;
        }
        case 2: {
            string name, description;
            double price;
            cout << "Введите название блюда: ";
            cin.ignore();
            getline(cin, name);
            cout << "Введите описание: ";
            getline(cin, description);
            cout << "Введите цену: ";
            price = Utils::getValidDoubleInput();

            int id = Utils::generateId();
            dishManager.addItem(make_shared<Dish>(id, name, description, price));
            cout << "Блюдо добавлено! ID: " << id << endl;
            break;
        }
        case 3: {
            string name, surname;
            cout << "Введите имя курьера: ";
            cin >> name;
            cout << "Введите фамилию курьера: ";
            cin >> surname;

            int id = Utils::generateId();
            courierManager.addItem(make_shared<Courier>(id, name, surname));
            cout << "Курьер добавлен! ID: " << id << endl;
            break;
        }
        case 0:
            break;
        default:
            cout << "Неверный выбор! Пожалуйста, выберите число от 0 до 3." << endl;
        }
    } while (choice != 0);
}

void RestaurantApp::removeData() {
    int choice;
    do {
        cout << "\n--- Удаление ---" << endl;
        cout << "1 клиента" << endl;
        cout << "2 блюдо из меню" << endl;
        cout << "3 курьера из системы" << endl;
        cout << "0 Назад" << endl;
        cout << "Ваш выбор: ";

        choice = Utils::getValidInput();

        switch (choice) {
        case 1: {
            cout << "\n--- Все клиенты ---" << endl;
            displayClientsTable();

            if (!clientManager.isEmpty()) {
                string login;
                cout << "Введите логин клиента для удаления: ";
                cin >> login;

                bool found = false;
                for (auto it = clientManager.getAllItems().begin(); it != clientManager.getAllItems().end(); ++it) {
                    auto c = dynamic_pointer_cast<Client>(*it);
                    if (c && c->getLogin() == login) {
                        clientManager.removeItem(stoi(login));
                        cout << "Клиент удален!" << endl;
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    cout << "Клиент не найден!" << endl;
                }
            }
            break;
        }
        case 2: {
            cout << "\n--- Все блюда ---" << endl;
            displayDishesTable();

            if (!dishManager.isEmpty()) {
                int id;
                cout << "Введите ID блюда для удаления: ";
                id = Utils::getValidInput();

                if (dishManager.getItem(id)) {
                    dishManager.removeItem(id);
                    cout << "Блюдо удалено!" << endl;
                }
                else {
                    cout << "Блюдо не найдено!" << endl;
                }
            }
            break;
        }
        case 3: {
            cout << "\n--- Все курьеры ---" << endl;
            displayCouriersTable();

            if (!courierManager.isEmpty()) {
                int id;
                cout << "Введите ID курьера для удаления: ";
                id = Utils::getValidInput();

                if (courierManager.getItem(id)) {
                    courierManager.removeItem(id);
                    cout << "Курьер удален!" << endl;
                }
                else {
                    cout << "Курьер не найден!" << endl;
                }
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Неверный выбор! Пожалуйста, выберите число от 0 до 3." << endl;
        }
    } while (choice != 0);
}

void RestaurantApp::editData() {
    int choice;
    do {
        cout << "\n--- Редактирование ---" << endl;
        cout << "1 блюда" << endl;
        cout << "2 курьера" << endl;
        cout << "0 Назад" << endl;
        cout << "Ваш выбор: ";

        choice = Utils::getValidInput();

        switch (choice) {
        case 1: {
            cout << "\n--- Все блюда ---" << endl;
            displayDishesTable();

            if (!dishManager.isEmpty()) {
                int id;
                cout << "Введите ID блюда для редактирования: ";
                id = Utils::getValidInput();

                auto dish = dishManager.getItem(id);
                if (dish) {
                    auto d = dynamic_pointer_cast<Dish>(dish);
                    string name, description;
                    double price;

                    cout << "Текущее название: " << d->getName() << endl;
                    cout << "Введите новое название (или Enter для пропуска): ";
                    cin.ignore();
                    getline(cin, name);
                    if (!name.empty()) d->setName(name);

                    cout << "Текущее описание: " << d->getDescription() << endl;
                    cout << "Введите новое описание (или Enter для пропуска): ";
                    getline(cin, description);
                    if (!description.empty()) d->setDescription(description);

                    cout << "Текущая цена: " << d->getPrice() << endl;
                    cout << "Введите новую цену (или -1 для пропуска): ";
                    price = Utils::getValidDoubleInput();
                    if (price >= 0) d->setPrice(price);

                    cout << "Блюдо обновлено!" << endl;
                }
                else {
                    cout << "Блюдо не найдено!" << endl;
                }
            }
            break;
        }
        case 2: {
            cout << "\n--- Все курьеры ---" << endl;
            displayCouriersTable();

            if (!courierManager.isEmpty()) {
                int id;
                cout << "Введите ID курьера для редактирования: ";
                id = Utils::getValidInput();

                auto courier = courierManager.getItem(id);
                if (courier) {
                    auto c = dynamic_pointer_cast<Courier>(courier);
                    string name, surname;

                    cout << "Текущее имя: " << c->getName() << endl;
                    cout << "Введите новое имя (или Enter для пропуска): ";
                    cin.ignore();
                    getline(cin, name);
                    if (!name.empty()) c->setName(name);

                    cout << "Текущая фамилия: " << c->getSurname() << endl;
                    cout << "Введите новую фамилию (или Enter для пропуска): ";
                    getline(cin, surname);
                    if (!surname.empty()) c->setSurname(surname);

                    cout << "Курьер обновлен!" << endl;
                }
                else {
                    cout << "Курьер не найдено!" << endl;
                }
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Неверный выбор! Пожалуйста, выберите число от 0 до 2." << endl;
        }
    } while (choice != 0);
}

void RestaurantApp::clientMenu() {
    int choice;
    do {
        cout << "\n=== Меню клиента ===" << endl;
        cout << "1 Просмотр " << endl;
        cout << "2 Сделать заказ" << endl;
        cout << "3 Проверить доставку" << endl;
        cout << "0 Выход" << endl;
        cout << "Ваш выбор: ";

        choice = Utils::getValidInput();

        switch (choice) {
        case 1: viewClientData(); break;
        case 2: makeOrder(); break;
        case 3: checkDelivery(); break;
        case 0: cout << "Выход из меню клиента!" << endl; break;
        default: cout << "Неверный выбор! Пожалуйста, выберите число от 0 до 3." << endl;
        }
    } while (choice != 0);
}

void RestaurantApp::makeOrder() {
    auto client = dynamic_pointer_cast<Client>(currentUser);
    if (!client) {
        cout << "Ошибка: вы не авторизованы как клиент!" << endl;
        return;
    }

    cout << "\n--- Меню ---" << endl;
    displayDishesTable();

    string address = client->getAddress();
    string phone = client->getPhone();

    if (address.empty()) {
        cout << "Введите адрес доставки: ";
        cin.ignore();
        getline(cin, address);
        client->setAddress(address);
    }

    if (phone.empty()) {
        cout << "Введите номер телефона: ";
        cin >> phone;
        client->setPhone(phone);
    }

    auto order = make_shared<Order>(Utils::generateId(), client, address, phone);

    int choice;
    do {
        int dishId;
        cout << "Введите ID блюда для добавления в заказ: ";
        dishId = Utils::getValidInput();

        bool found = false;
        for (const auto& dish : dishManager.getAllItems()) {
            auto d = dynamic_pointer_cast<Dish>(dish);
            if (d && d->getId() == dishId) {
                order->addDish(d);
                cout << "Блюдо \"" << d->getName() << "\" добавлено!" << endl;
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Блюдо не найдено!" << endl;
        }

        cout << "1. Добавить еще блюдо\n2. Завершить заказ\nВыберите: ";
        choice = Utils::getValidInput();
    } while (choice == 1);

    orderManager.addItem(order);
    cout << "\n=== Заказ оформлен! ===" << endl;
    cout << "ID заказа: " << order->getId() << endl;
    cout << "Общая стоимость: " << order->getTotalPrice() << " руб." << endl;
    cout << "Статус: ожидает назначения курьера" << endl;
}

void RestaurantApp::viewClientData() {
    int choice;
    do {
        cout << "\n--- Просмотр ---" << endl;
        cout << "1 меню" << endl;
        cout << "2 своего заказа" << endl;
        cout << "0 Назад" << endl;
        cout << "Ваш выбор: ";

        choice = Utils::getValidInput();

        switch (choice) {
        case 1:
            cout << "\n--- Меню ---" << endl;
            displayDishesTable();
            break;
        case 2:
            cout << "\n--- Ваши заказы ---" << endl;
            displayClientOrdersTable();
            break;
        case 0:
            break;
        default:
            cout << "Неверный выбор! Пожалуйста, выберите 0, 1 или 2." << endl;
        }
    } while (choice != 0);
}

void RestaurantApp::checkDelivery() {
    auto client = dynamic_pointer_cast<Client>(currentUser);
    if (!client) {
        cout << "Ошибка: вы не авторизованы как клиент!" << endl;
        return;
    }

    bool found = false;
    for (const auto& order : orderManager.getAllItems()) {
        auto o = dynamic_pointer_cast<Order>(order);
        if (o && o->getClient()->getLogin() == client->getLogin()) {
            if (!found) {
                cout << "\n--- Ваши заказы ---" << endl;
                found = true;
            }
            cout << *o << endl;

            if (o->getStatus() == "в пути") {
                cout << "Заказ в пути. Подтвердить получение? (1 - да, 0 - нет): ";
                int confirm = Utils::getValidInput();
                if (confirm == 1) {
                    o->completeOrder();
                    cout << "Заказ доставлен! Спасибо за заказ!" << endl;
                }
            }
            else if (o->getStatus() == "ожидает назначения") {
                cout << "Заказ ожидает назначения курьера." << endl;
            }
        }
    }

    if (!found) {
        cout << "У вас нет заказов." << endl;
    }
}

int main() {

    setlocale(LC_ALL, "Russian");

    try {
        RestaurantApp app;
        app.run();
    }
    catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }

    return 0;
}