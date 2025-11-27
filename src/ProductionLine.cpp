#include "../include/ProductionLine.h"
#include <algorithm>
#include <numeric>
#include <cmath>

/**
 * @brief Конструктор производственной линии
 * @param workstations Вектор рабочих станций для инициализации
 */
ProductionLine::ProductionLine(const std::vector<Workstation>& workstations) 
    : workstations(workstations) {}

/**
 * @brief Получить список всех станков на линии
 * @return Константная ссылка на вектор станков
 */
const std::vector<Workstation>& ProductionLine::getWorkstations() const {
    return workstations;
}

/**
 * @brief Добавить станок на производственную линию
 * @param workstation Станок для добавления
 */
void ProductionLine::addWorkstation(const Workstation& workstation) {
    workstations.push_back(workstation);
}

/**
 * @brief Получить станок по индексу
 * @param index Индекс станка
 * @return Ссылка на станок
 */
Workstation& ProductionLine::getWorkstation(int index) {
    return workstations[index];
}

/**
 * @brief Вычислить общую загрузку линии (максимальную загрузку среди станков)
 * @return Максимальное время загрузки среди всех станков
 */
int ProductionLine::calculateMakespan() const {
    int maxLoad = 0;
    for (const auto& workstation : workstations) {
        int load = workstation.calculateTotalLoad();
        if (load > maxLoad) {
            maxLoad = load;
        }
    }
    return maxLoad;
}

/**
 * @brief Вычислить дисперсию загрузки между станками
 * @return Значение дисперсии загрузки
 */
double ProductionLine::calculateLoadVariance() const {
    if (workstations.empty()) return 0.0;
    
    // Вычислить среднюю загрузку
    double sum = 0.0;
    for (const auto& workstation : workstations) {
        sum += workstation.calculateTotalLoad();
    }
    double mean = sum / workstations.size();
    
    // Вычислить дисперсию
    double variance = 0.0;
    for (const auto& workstation : workstations) {
        double diff = workstation.calculateTotalLoad() - mean;
        variance += diff * diff;
    }
    return variance / workstations.size();
}

/**
 * @brief Вычислить целевую функцию для оптимизации
 * @return Значение целевой функции (чем меньше, тем лучше балансировка)
 */
double ProductionLine::calculateFitness() const {
    // Можно использовать makespan или комбинацию метрик
    return calculateMakespan(); // + calculateLoadVariance();
}

/**
 * @brief Проверить, что все операции распределены корректно
 * @param totalOperations Общее количество операций, которые должны быть распределены
 * @return true если распределение корректно, false иначе
 */
bool ProductionLine::isValid(int totalOperations) const {
    int distributedOperations = 0;
    for (const auto& workstation : workstations) {
        distributedOperations += workstation.getOperations().size();
    }
    return distributedOperations == totalOperations;
}