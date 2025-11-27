#include "../include/BalanceProblem.h"
#include <random>
#include <algorithm>

/**
 * @brief Конструктор задачи балансировки
 * @param operations Вектор всех операций для распределения
 * @param numWorkstations Количество рабочих станков на линии
 */
BalanceProblem::BalanceProblem(const std::vector<Operation>& operations, int numWorkstations)
    : operations(operations), numWorkstations(numWorkstations) {}

/**
 * @brief Получить начальное состояние (случайное распределение операций)
 * @return Производственная линия со случайным распределением операций
 */
ProductionLine BalanceProblem::getInitialState() const {
    std::vector<Workstation> workstations;
    for (int i = 0; i < numWorkstations; ++i) {
        workstations.push_back(Workstation(i));
    }
    
    // Случайно распределяем операции по станкам
    std::random_device rd;
    std::mt19937 gen(rd());
    
    for (const auto& operation : operations) {
        std::uniform_int_distribution<> dist(0, numWorkstations - 1);
        int stationIndex = dist(gen);
        workstations[stationIndex].addOperation(operation);
    }
    
    return ProductionLine(workstations);
}

/**
 * @brief Получить все соседние состояния от текущего
 * @param current Текущее состояние производственной линии
 * @return Вектор соседних состояний (все возможные перемещения одной операции)
 */
std::vector<ProductionLine> BalanceProblem::getNeighbors(const ProductionLine& current) const {
    std::vector<ProductionLine> neighbors;
    const auto& workstations = current.getWorkstations();
    
    // Для каждой операции на каждом станке
    for (int fromStation = 0; fromStation < workstations.size(); ++fromStation) {
        const auto& operations = workstations[fromStation].getOperations();
        
        for (int opIndex = 0; opIndex < operations.size(); ++opIndex) {
            // Попробовать переместить операцию на каждый другой станок
            for (int toStation = 0; toStation < workstations.size(); ++toStation) {
                if (fromStation != toStation) {
                    // Создаем копию текущей линии
                    std::vector<Workstation> newWorkstations = workstations;
                    
                    // Перемещаем операцию
                    Operation opToMove = operations[opIndex];
                    newWorkstations[fromStation].removeOperation(opToMove.getId());
                    newWorkstations[toStation].addOperation(opToMove);
                    
                    neighbors.push_back(ProductionLine(newWorkstations));
                }
            }
        }
    }
    
    return neighbors;
}

/**
 * @brief Получить случайное соседнее состояние
 * @param current Текущее состояние производственной линии
 * @return Случайное соседнее состояние
 */
ProductionLine BalanceProblem::getRandomNeighbor(const ProductionLine& current) const {
    std::random_device rd;
    std::mt19937 gen(rd());
    const auto& workstations = current.getWorkstations();
    
    // Выбираем случайный станок-источник (который имеет хотя бы одну операцию)
    std::vector<int> nonEmptyStations;
    for (int i = 0; i < workstations.size(); ++i) {
        if (!workstations[i].getOperations().empty()) {
            nonEmptyStations.push_back(i);
        }
    }
    
    if (nonEmptyStations.empty()) {
        return current; // Нет операций для перемещения
    }
    
    std::uniform_int_distribution<> stationDist(0, nonEmptyStations.size() - 1);
    int fromStation = nonEmptyStations[stationDist(gen)];
    
    // Выбираем случайную операцию на станке-источнике
    const auto& operations = workstations[fromStation].getOperations();
    std::uniform_int_distribution<> opDist(0, operations.size() - 1);
    int opIndex = opDist(gen);
    
    // Выбираем случайный станок-назначение (отличный от источника)
    std::vector<int> possibleDestinations;
    for (int i = 0; i < workstations.size(); ++i) {
        if (i != fromStation) {
            possibleDestinations.push_back(i);
        }
    }
    
    std::uniform_int_distribution<> destDist(0, possibleDestinations.size() - 1);
    int toStation = possibleDestinations[destDist(gen)];
    
    // Создаем новое состояние с перемещенной операцией
    std::vector<Workstation> newWorkstations = workstations;
    Operation opToMove = operations[opIndex];
    newWorkstations[fromStation].removeOperation(opToMove.getId());
    newWorkstations[toStation].addOperation(opToMove);
    
    return ProductionLine(newWorkstations);
}

/**
 * @brief Оценить качество состояния (целевая функция)
 * @param state Состояние для оценки
 * @return Значение целевой функции (чем меньше, тем лучше)
 */
double BalanceProblem::evaluate(const ProductionLine& state) const {
    return state.calculateFitness();
}

/**
 * @brief Получить количество операций в задаче
 * @return Общее количество операций
 */
int BalanceProblem::getNumOperations() const {
    return operations.size();
}

/**
 * @brief Получить количество станков в задаче
 * @return Количество рабочих станков
 */
int BalanceProblem::getNumWorkstations() const {
    return numWorkstations;
}

/**
 * @brief Получить все операции задачи
 * @return Вектор всех операций
 */
const std::vector<Operation>& BalanceProblem::getAllOperations() const {
    return operations;
}