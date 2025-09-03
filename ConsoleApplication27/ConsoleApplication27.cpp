#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

struct Car {
    std::string brand;
    std::string model;
    int         year;
    std::string color;
};

void addCar(std::vector<Car>& inventory, const Car& car) {
    inventory.push_back(car);
    std::cout << "Автомобіль додано успішно!\n";
}

void changeColor(std::vector<Car>& inventory, const std::string& model, const std::string& newColor) {
    bool found = false;
    for (auto& c : inventory) {
        if (c.model == model) {
            c.color = newColor;
            found = true;
        }
    }
    if (found)
        std::cout << "Колір змінено успішно!\n";
    else
        std::cout << "Автомобіль із моделлю '" << model << "' не знайдено.\n";
}

void deleteByModel(std::vector<Car>& inventory, const std::string& model) {
    auto oldSize = inventory.size();
    inventory.erase(std::remove_if(inventory.begin(), inventory.end(),
        [&](const Car& c) { return c.model == model; }),
        inventory.end());

    if (inventory.size() < oldSize)
        std::cout << "Автомобіль видалено успішно!\n";
    else
        std::cout << "Автомобіль із моделлю '" << model << "' не знайдено.\n";
}

void listCars(const std::vector<Car>& inventory) {
    if (inventory.empty()) {
        std::cout << "Список порожній.\n";
        return;
    }

    std::cout << std::left
        << std::setw(15) << "Марка"
        << std::setw(15) << "Модель"
        << std::setw(10) << "Рік"
        << std::setw(15) << "Колір" << '\n';
    std::cout << std::string(55, '-') << '\n';

    for (const auto& c : inventory) {
        std::cout << std::setw(15) << c.brand
            << std::setw(15) << c.model
            << std::setw(10) << c.year
            << std::setw(15) << c.color << '\n';
    }
}

void menu() {
    std::cout << "\n========== МЕНЮ АВТОСАЛОНУ ==========" << '\n'
        << "1. Додати автомобіль" << '\n'
        << "2. Змінити колір автомобіля" << '\n'
        << "3. Видалити автомобіль за моделлю" << '\n'
        << "4. Вивести список усіх автомобілів" << '\n'
        << "0. Вийти" << '\n'
        << "=====================================" << '\n'
        << "Ваш вибір: ";
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    std::vector<Car> inventory;
    int choice;

    do {
        menu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Невірне значення! Спробуйте ще раз.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
        case 1: {
            Car car;
            std::cout << "Введіть марку: ";
            std::getline(std::cin, car.brand);
            std::cout << "Введіть модель: ";
            std::getline(std::cin, car.model);
            std::cout << "Введіть рік випуску: ";
            std::cin >> car.year;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Введіть колір: ";
            std::getline(std::cin, car.color);
            addCar(inventory, car);
            break;
        }
        case 2: {
            std::string model, color;
            std::cout << "Введіть модель автомобіля: ";
            std::getline(std::cin, model);
            std::cout << "Введіть новий колір: ";
            std::getline(std::cin, color);
            changeColor(inventory, model, color);
            break;
        }
        case 3: {
            std::string model;
            std::cout << "Введіть модель для видалення: ";
            std::getline(std::cin, model);
            deleteByModel(inventory, model);
            break;
        }
        case 4:
            listCars(inventory);
            break;
        case 0:
            std::cout << "Вихід з програми.\n";
            break;
        default:
            std::cout << "Невірний вибір! Спробуйте ще раз.\n";
        }

    } while (choice != 0);

    return 0;
}