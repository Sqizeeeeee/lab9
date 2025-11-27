#include "../include/SimulatedAnnealingSolver.h"
#include <cmath>
#include <random>

/**
 * @brief Конструктор решателя
 * @param initialTemperature Начальная температура алгоритма
 * @param coolingRate Скорость охлаждения (коэффициент уменьшения температуры)
 * @param maxIterations Максимальное количество итераций алгоритма
 */
SimulatedAnnealingSolver::SimulatedAnnealingSolver(double initialTemperature, 
                                                   double coolingRate, 
                                                   int maxIterations)
    : initialTemperature(initialTemperature), coolingRate(coolingRate), 
      maxIterations(maxIterations), iterationsCount(0), bestFitness(0.0),
      currentTemperature(initialTemperature) {}

/**
 * @brief Решить задачу балансировки методом имитации отжига
 * @param problem Задача балансировки для решения
 * @return Найденное решение (производственная линия)
 */
ProductionLine SimulatedAnnealingSolver::solve(const BalanceProblem& problem) {
    iterationsCount = 0;
    currentTemperature = initialTemperature;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> probDist(0.0, 1.0);
    
    ProductionLine current = problem.getInitialState();
    bestFitness = problem.evaluate(current);
    ProductionLine bestSolution = current;
    
    while (iterationsCount < maxIterations && currentTemperature > 1e-8) {
        iterationsCount++;
        
        // Получаем случайного соседа
        ProductionLine neighbor = problem.getRandomNeighbor(current);
        double currentFitness = problem.evaluate(current);
        double neighborFitness = problem.evaluate(neighbor);
        
        double deltaE = neighborFitness - currentFitness;
        
        // Если сосед лучше, всегда принимаем его
        if (deltaE < 0) {
            current = neighbor;
            currentFitness = neighborFitness;
            
            // Обновляем лучшее решение
            if (currentFitness < bestFitness) {
                bestFitness = currentFitness;
                bestSolution = current;
            }
        } else {
            // Если сосед хуже, принимаем его с вероятностью exp(-ΔE/T)
            double acceptanceProbability = std::exp(-deltaE / currentTemperature);
            if (probDist(gen) < acceptanceProbability) {
                current = neighbor;
            }
        }
        
        // Обновляем температуру по расписанию
        currentTemperature = schedule(iterationsCount);
    }
    
    return bestSolution;
}

/**
 * @brief Получить количество выполненных итераций из последнего запуска
 * @return Количество итераций
 */
int SimulatedAnnealingSolver::getIterationsCount() const {
    return iterationsCount;
}

/**
 * @brief Получить значение целевой функции из последнего запуска
 * @return Лучшее значение целевой функции
 */
double SimulatedAnnealingSolver::getBestFitness() const {
    return bestFitness;
}

/**
 * @brief Получить текущую температуру (для тестирования)
 * @return Текущее значение температуры
 */
double SimulatedAnnealingSolver::getCurrentTemperature() const {
    return currentTemperature;
}

/**
 * @brief Вычислить температуру по расписанию
 * @param iteration Номер текущей итерации
 * @return Значение температуры для данной итерации
 */
double SimulatedAnnealingSolver::schedule(int iteration) const {
    // Экспоненциальное охлаждение: T = T0 * (coolingRate)^iteration
    return initialTemperature * std::pow(coolingRate, iteration);
}