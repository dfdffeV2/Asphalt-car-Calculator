#include "Car.h"
#include <iostream>
#include <cstdlib>
#include <limits>

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main() {
    std::string currentGarage = "garage.csv"; // по умолчанию основной
    std::vector<Car> cars = loadCars(currentGarage);

    while (true) {
        clearScreen(); // очищаем перед выводом меню
        std::cout << "\n--- Menu ---\n";
        std::cout << "1. Show cars\n";
        std::cout << "2. Show race results\n";
        std::cout << "3. Add car\n";
        std::cout << "4. Edit car\n";
        std::cout << "5. Switch garage (garage/test)\n";
        std::cout << "6. Exit\n";
        std::cout << "Choice: ";

        int choice;
        std::cin >> choice;

        clearScreen(); // очищаем после выбора, чтобы результат функции был отдельно

        if (choice == 1) {
            printCars(cars);
        }
        else if (choice == 2) {
            double DISTANCE;
            std::cout << "Enter distance (meters): ";
            std::cin >> DISTANCE;

            int trackType;
            std::cout << "Choose track type: 1 - Straight, 2 - Mixed, 3 - Technical: ";
            std::cin >> trackType;

            print_rating(cars, DISTANCE, trackType);
        }
        else if (choice == 3) {
            addCar(cars);
        }
        else if (choice == 4) {
            editCar(cars);
        }
        else if (choice == 5) {
            saveCars(currentGarage, cars);

            if (currentGarage == "garage.csv") {
                currentGarage = "test.csv";
                std::cout << "Switched to TEST garage\n";
            } else {
                currentGarage = "garage.csv";
                std::cout << "Switched to MAIN garage\n";
            }
            cars = loadCars(currentGarage);
        }
        else if (choice == 6) {
            std::cout << "Saving garage...\n";
            saveCars(currentGarage, cars);
            break;
        }
        else {
            std::cout << "Wrong choice!\n";
        }

        std::cout << "\nPress Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get(); // ждём Enter перед обновлением меню
    }

    return 0;
}