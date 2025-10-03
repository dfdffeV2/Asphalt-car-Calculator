#pragma once
#include <string>
#include <vector>

struct Car {
    std::string name;
    double speed;        // km/h (вводим в км/ч)
    double acceleration; // m/s^2
    double handling;
    double nitro;
    double time = 0;     // время гонки (с)
};

std::vector<Car> loadCars(const std::string& filename);
void saveCars(const std::string& filename, const std::vector<Car>& cars);
void addCar(std::vector<Car>& cars);
void editCar(std::vector<Car>& cars);
void printCars(const std::vector<Car>& cars);
std::array<double,4> getWeights(int trackType);
double calcEffectiveSpeed(const Car& car, const std::array<double,4>& w);
double calcTime(double distance, const Car& car, const std::array<double,4>& w);
void print_rating(const std::vector<Car>& cars, double distance, int trackType);;