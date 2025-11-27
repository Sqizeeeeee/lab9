#include "../include/HillClimbingSolver.h"
#include <algorithm>

/**
 * @brief Конструктор решателя
 * @param maxIterations Максимальное количество итераций алгоритма
 * @param maxPlateauSteps Максимальное количество шагов без улучшения
 */
HillClimbingSolver::HillClimbingSolver(int maxIterations, int maxPlateauSteps)
    : maxIterations(maxIterations), maxPlateauSteps(maxPlateauSteps),
      iterationsCount(0), bestFitness(0.0) {}

/**
 * @brief Решить задачу балансировки методом восхождения на холм
 * @param problem Задача балансировки для решения
 * @return Найденное решение (производственная линия)
 */
ProductionLine HillClimbingSolver::solve(const BalanceProblem& problem) {
    iterationsCount = 0;
    ProductionLine current = problem.getInitialState();
    bestFitness = problem.evaluate(current);
    
    int plateauSteps = 0;
    
    while (iterationsCount < maxIterations && plateauSteps < maxPlateauSteps) {
        iterationsCount++;
        
        // Получаем всех соседей и находим лучшего
        std::vector<ProductionLine> neighbors = problem.getNeighbors(current);
        ProductionLine bestNeighbor = current;
        double bestNeighborFitness = bestFitness;
        
        for (const auto& neighbor : neighbors) {
            double neighborFitness = problem.evaluate(neighbor);
            if (neighborFitness < bestNeighborFitness) {
                bestNeighbor = neighbor;
                bestNeighborFitness = neighborFitness;
            }
        }
        
        // Если улучшения нет, увеличиваем счетчик плато
        if (bestNeighborFitness >= bestFitness) {
            plateauSteps++;
        } else {
            // Если нашли улучшение, обновляем текущее состояние
            current = bestNeighbor;
            bestFitness = bestNeighborFitness;
            plateauSteps = 0;
        }
    }
    
    return current;
}

/**
 * @brief Получить количество выполненных итераций из последнего запуска
 * @return Количество итераций
 */
int HillClimbingSolver::getIterationsCount() const {
    return iterationsCount;
}

/**
 * @brief Получить значение целевой функции из последнего запуска
 * @return Лучшее значение целевой функции
 */
double HillClimbingSolver::getBestFitness() const {
    return bestFitness;
}