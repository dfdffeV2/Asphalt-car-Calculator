#include "Car.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <array>

// ==================== LOAD / SAVE ====================

std::vector<Car> loadCars(const std::string& filename) {
    std::vector<Car> cars;
    std::ifstream file(filename);

    if (!file.is_open()) return cars;

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string name;
        double speed, accel, handling, nitro;
        char comma;

        std::getline(ss, name, ',');
        ss >> speed >> comma >> accel >> comma >> handling >> comma >> nitro;
        cars.push_back({name, speed, accel, handling, nitro});
    }
    return cars;
}

void saveCars(const std::string& filename, const std::vector<Car>& cars) {
    std::ofstream file(filename);
    for (auto& car : cars) {
        file << car.name << ","
             << car.speed << ","
             << car.acceleration << ","
             << car.handling << ","
             << car.nitro << "\n";
    }
}

// ==================== ADD / EDIT ====================

void addCar(std::vector<Car>& cars) {
    Car c;
    std::cout << "Enter car name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
    std::getline(std::cin, c.name);

    std::cout << "Enter speed: ";
    std::cin >> c.speed;
    std::cout << "Enter acceleration: ";
    std::cin >> c.acceleration;
    std::cout << "Enter handling: ";
    std::cin >> c.handling;
    std::cout << "Enter nitro: ";
    std::cin >> c.nitro;

    cars.push_back(c);
    std::cout << "Car added!\n";
}

void editCar(std::vector<Car>& cars) {
    printCars(cars);
    std::cout << "Enter car number to edit: ";
    int idx; 
    std::cin >> idx;

    if (idx < 1 || idx > (int)cars.size()) {
        std::cout << "Invalid number!\n";
        return;
    }

    Car& c = cars[idx - 1];
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистка буфера
    std::cout << "Editing car: " << c.name << "\n";

    // Name
    std::cout << "Enter new name (" << c.name << "): ";
    std::string input;
    std::getline(std::cin, input);
    if (!input.empty()) c.name = input;

    // Generic function for numeric input
    auto editDouble = [](const std::string& prompt, double& value) {
        std::cout << prompt << " (" << value << "): ";
        std::string line;
        std::getline(std::cin, line);
        if (!line.empty()) {
            std::stringstream ss(line);
            double newVal;
            if (ss >> newVal) value = newVal;
        }
    };

    editDouble("Enter new speed", c.speed);
    editDouble("Enter new acceleration", c.acceleration);
    editDouble("Enter new handling", c.handling);
    editDouble("Enter new nitro", c.nitro);

    std::cout << "Car updated!\n";
}

// ==================== PRINT ====================

void printCars(const std::vector<Car>& cars) {
    std::cout << "\nCar list:\n";
    std::cout << std::left
              << std::setw(5)  << "#"
              << std::setw(45) << "Name"
              << std::setw(13) << "Speed"
              << std::setw(14) << "Acceleration"
              << std::setw(10) << "Handling"
              << std::setw(8)  << "Nitro"
              << "\n";
    std::cout << std::string(92, '-') << "\n";

    int i = 1;
    for (auto& car : cars) {
        std::cout << std::setw(5)  << i++
                  << std::setw(45) << car.name
                  << std::setw(13) << std::fixed << std::setprecision(2) << car.speed
                  << std::setw(14) << car.acceleration
                  << std::setw(10) << car.handling
                  << std::setw(8)  << car.nitro
                  << "\n";
    }
}

// ==================== CALCULATIONS ====================

// Таблица весов для трасс
std::array<double,4> getWeights(int trackType) {
    switch(trackType) {
        case 1: return {0.5, 0.2, 0.1, 0.2}; // прямая
        case 2: return {0.35, 0.25, 0.2, 0.2}; // смешанная
        case 3: return {0.25, 0.3, 0.35, 0.1}; // техническая
        default: return {0.35, 0.25, 0.2, 0.2}; // по умолчанию — смешанная
    }
}

double calcEffectiveSpeed(const Car& car, const std::array<double,4>& w) {
    return car.speed       * w[0] +
           car.acceleration* w[1] +
           car.handling    * w[2] +
           car.nitro       * w[3];
}

double calcTime(double distance, const Car& car, const std::array<double,4>& w) {
    double effSpeed = calcEffectiveSpeed(car, w);
    return distance / effSpeed; // псевдо-время (чем меньше, тем лучше)
}

void print_rating(const std::vector<Car>& cars, double distance, int trackType) {
    auto weights = getWeights(trackType);

    struct Result {
        const Car* car;
        double time;
    };
    std::vector<Result> results;

    for (const auto &c : cars) {
        results.push_back({&c, calcTime(distance, c, weights)});
    }

    std::sort(results.begin(), results.end(),
              [](const Result &a, const Result &b) {
                  return a.time < b.time;
              });

    std::cout << "\nRace results (" << distance / 1000.0 << " km):\n";
    std::cout << std::left
              << std::setw(5)  << "#"
              << std::setw(45) << "Name"
              << std::setw(13) << "Time(s)"
              << std::setw(8)  << "Rank"
              << std::setw(13) << "Speed"
              << std::setw(14) << "Acceleration"
              << std::setw(10) << "Handling"
              << std::setw(8)  << "Nitro"
              << "\n";

    std::cout << std::string(113, '-') << "\n";

    int pos = 1;
    double bestTime = results.front().time;

    for (auto &r : results) {
        int rankPoints = static_cast<int>((bestTime / r.time) * 1000);

        std::cout << std::left << std::setw(5)  << pos++
                  << std::setw(45) << r.car->name
                  << std::setw(13) << std::fixed << std::setprecision(2) << r.time
                  << std::setw(8)  << rankPoints
                  << std::setw(13) << r.car->speed
                  << std::setw(14) << r.car->acceleration
                  << std::setw(10) << r.car->handling
                  << std::setw(8)  << r.car->nitro
                  << "\n";
    }
}
