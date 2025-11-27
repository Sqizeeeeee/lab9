#include "../include/Evaluator.h"
#include <cmath>
#include <numeric>
#include <algorithm>

/**
 * @brief Вычислить время выполнения всей линии (максимальную загрузку)
 * @param line Производственная линия для оценки
 * @return Время выполнения (максимальная загрузка среди станков)
 */
int Evaluator::calculateMakespan(const ProductionLine& line) {
    return line.calculateMakespan();
}

/**
 * @brief Вычислить дисперсию загрузки между станками
 * @param line Производственная линия для оценки
 * @return Дисперсия загрузки станков
 */
double Evaluator::calculateLoadVariance(const ProductionLine& line) {
    return line.calculateLoadVariance();
}

/**
 * @brief Вычислить стандартное отклонение загрузки
 * @param line Производственная линия для оценки
 * @return Стандартное отклонение загрузки станков
 */
double Evaluator::calculateLoadStdDev(const ProductionLine& line) {
    return std::sqrt(calculateLoadVariance(line));
}

/**
 * @brief Вычислить коэффициент вариации загрузки
 * @param line Производственная линия для оценки
 * @return Коэффициент вариации (стандартное отклонение / среднее значение)
 */
double Evaluator::calculateCoefficientOfVariation(const ProductionLine& line) {
    double mean = calculateAverageLoad(line);
    if (mean == 0.0) return 0.0;
    return calculateLoadStdDev(line) / mean;
}

/**
 * @brief Вычислить эффективность балансировки линии
 * @param line Производственная линия для оценки
 * @return Эффективность балансировки (0-1, где 1 - идеальная балансировка)
 */
double Evaluator::calculateBalanceEfficiency(const ProductionLine& line) {
    const auto& workstations = line.getWorkstations();
    if (workstations.empty()) return 0.0;
    
    int totalLoad = 0;
    int maxLoad = 0;
    
    for (const auto& workstation : workstations) {
        int load = workstation.calculateTotalLoad();
        totalLoad += load;
        if (load > maxLoad) {
            maxLoad = load;
        }
    }
    
    if (maxLoad == 0) return 0.0;
    
    double averageLoad = static_cast<double>(totalLoad) / workstations.size();
    return averageLoad / maxLoad;
}

/**
 * @brief Проверить, является ли распределение допустимым
 * @param line Производственная линия для проверки
 * @param totalOperations Общее количество операций, которые должны быть распределены
 * @return true если распределение допустимо, false иначе
 */
bool Evaluator::isValidDistribution(const ProductionLine& line, int totalOperations) {
    return line.isValid(totalOperations);
}

/**
 * @brief Вычислить среднюю загрузку станков
 * @param line Производственная линия для оценки
 * @return Средняя загрузка станков
 */
double Evaluator::calculateAverageLoad(const ProductionLine& line) {
    const auto& workstations = line.getWorkstations();
    if (workstations.empty()) return 0.0;
    
    double sum = 0.0;
    for (const auto& workstation : workstations) {
        sum += workstation.calculateTotalLoad();
    }
    return sum / workstations.size();
}