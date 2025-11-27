#include "../include/NeighborGenerator.h"
#include <random>

/**
 * @brief Сгенерировать все возможные соседние состояния
 * @param current Текущее состояние производственной линии
 * @return Вектор всех соседних состояний (перемещение одной операции)
 */
std::vector<ProductionLine> NeighborGenerator::generateAllNeighbors(const ProductionLine& current) {
    std::vector<ProductionLine> neighbors;
    const auto& workstations = current.getWorkstations();
    
    for (int fromStation = 0; fromStation < workstations.size(); ++fromStation) {
        const auto& operations = workstations[fromStation].getOperations();
        
        for (int opIndex = 0; opIndex < operations.size(); ++opIndex) {
            for (int toStation = 0; toStation < workstations.size(); ++toStation) {
                if (fromStation != toStation) {
                    ProductionLine neighbor = generateMoveNeighbor(current, fromStation, opIndex, toStation);
                    neighbors.push_back(neighbor);
                }
            }
        }
    }
    
    return neighbors;
}

/**
 * @brief Сгенерировать случайное соседнее состояние
 * @param current Текущее состояние производственной линии
 * @return Случайное соседнее состояние
 */
ProductionLine NeighborGenerator::generateRandomNeighbor(const ProductionLine& current) {
    std::random_device rd;
    std::mt19937 gen(rd());
    const auto& workstations = current.getWorkstations();
    
    // Находим станки с хотя бы одной операцией
    std::vector<int> nonEmptyStations;
    for (int i = 0; i < workstations.size(); ++i) {
        if (!workstations[i].getOperations().empty()) {
            nonEmptyStations.push_back(i);
        }
    }
    
    if (nonEmptyStations.empty()) {
        return current;
    }
    
    // Выбираем случайный станок-источник
    std::uniform_int_distribution<> stationDist(0, nonEmptyStations.size() - 1);
    int fromStation = nonEmptyStations[stationDist(gen)];
    
    // Выбираем случайную операцию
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
    
    if (possibleDestinations.empty()) {
        return current;
    }
    
    std::uniform_int_distribution<> destDist(0, possibleDestinations.size() - 1);
    int toStation = possibleDestinations[destDist(gen)];
    
    return generateMoveNeighbor(current, fromStation, opIndex, toStation);
}

/**
 * @brief Сгенерировать соседнее состояние перемещением операции
 * @param current Текущее состояние производственной линии
 * @param fromStation Индекс станка-источника
 * @param operationIndex Индекс операции на станке-источнике
 * @param toStation Индекс станка-назначения
 * @return Новое состояние после перемещения операции
 */
ProductionLine NeighborGenerator::generateMoveNeighbor(const ProductionLine& current,
                                                     int fromStation,
                                                     int operationIndex,
                                                     int toStation) {
    if (!isValidMove(current, fromStation, operationIndex, toStation)) {
        return current;
    }
    
    std::vector<Workstation> newWorkstations = current.getWorkstations();
    const auto& operationToMove = newWorkstations[fromStation].getOperations()[operationIndex];
    
    // Удаляем операцию из исходного станка и добавляем в целевой
    newWorkstations[fromStation].removeOperation(operationToMove.getId());
    newWorkstations[toStation].addOperation(operationToMove);
    
    return ProductionLine(newWorkstations);
}

/**
 * @brief Сгенерировать соседнее состояние обменом операций
 * @param current Текущее состояние производственной линии
 * @param station1 Индекс первого станка
 * @param op1Index Индекс операции на первом станке
 * @param station2 Индекс второго станка
 * @param op2Index Индекс операции на втором станке
 * @return Новое состояние после обмена операций
 */
ProductionLine NeighborGenerator::generateSwapNeighbor(const ProductionLine& current,
                                                     int station1,
                                                     int op1Index,
                                                     int station2,
                                                     int op2Index) {
    const auto& workstations = current.getWorkstations();
    
    if (station1 < 0 || station1 >= workstations.size() ||
        station2 < 0 || station2 >= workstations.size() ||
        op1Index < 0 || op1Index >= workstations[station1].getOperations().size() ||
        op2Index < 0 || op2Index >= workstations[station2].getOperations().size()) {
        return current;
    }
    
    std::vector<Workstation> newWorkstations = workstations;
    Operation op1 = newWorkstations[station1].getOperations()[op1Index];
    Operation op2 = newWorkstations[station2].getOperations()[op2Index];
    
    // Удаляем операции и добавляем их на другие станки
    newWorkstations[station1].removeOperation(op1.getId());
    newWorkstations[station2].removeOperation(op2.getId());
    
    newWorkstations[station1].addOperation(op2);
    newWorkstations[station2].addOperation(op1);
    
    return ProductionLine(newWorkstations);
}

/**
 * @brief Получить количество возможных соседних состояний
 * @param current Текущее состояние производственной линии
 * @return Количество всех возможных соседних состояний
 */
int NeighborGenerator::getNeighborsCount(const ProductionLine& current) {
    const auto& workstations = current.getWorkstations();
    int count = 0;
    
    for (int fromStation = 0; fromStation < workstations.size(); ++fromStation) {
        int operationsCount = workstations[fromStation].getOperations().size();
        int possibleDestinations = workstations.size() - 1; // все станки кроме текущего
        count += operationsCount * possibleDestinations;
    }
    
    return count;
}

/**
 * @brief Проверить валидность индексов для генерации соседа
 * @param current Текущее состояние производственной линии
 * @param fromStation Индекс станка-источника
 * @param operationIndex Индекс операции
 * @param toStation Индекс станка-назначения
 * @return true если индексы валидны, false иначе
 */
bool NeighborGenerator::isValidMove(const ProductionLine& current,
                                  int fromStation,
                                  int operationIndex,
                                  int toStation) {
    const auto& workstations = current.getWorkstations();
    
    return fromStation >= 0 && fromStation < workstations.size() &&
           toStation >= 0 && toStation < workstations.size() &&
           fromStation != toStation &&
           operationIndex >= 0 && 
           operationIndex < workstations[fromStation].getOperations().size();
}