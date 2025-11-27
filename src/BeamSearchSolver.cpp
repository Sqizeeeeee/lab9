#include "../include/BeamSearchSolver.h"
#include <algorithm>
#include <vector>

/**
 * @brief Конструктор решателя
 * @param beamWidth Ширина луча (количество сохраняемых состояний на каждом шаге)
 * @param maxIterations Максимальное количество итераций алгоритма
 */
BeamSearchSolver::BeamSearchSolver(int beamWidth, int maxIterations)
    : beamWidth(beamWidth), maxIterations(maxIterations),
      iterationsCount(0), bestFitness(0.0) {}

/**
 * @brief Решить задачу балансировки методом поиска по лучу
 * @param problem Задача балансировки для решения
 * @return Найденное решение (производственная линия)
 */
ProductionLine BeamSearchSolver::solve(const BalanceProblem& problem) {
    iterationsCount = 0;
    
    // Инициализируем лучшие состояния начальным состоянием
    std::vector<ProductionLine> bestStates;
    bestStates.push_back(problem.getInitialState());
    bestFitness = problem.evaluate(bestStates[0]);
    
    while (iterationsCount < maxIterations) {
        iterationsCount++;
        
        // Генерируем всех соседей для всех текущих лучших состояний
        std::vector<ProductionLine> allNeighbors;
        for (const auto& state : bestStates) {
            std::vector<ProductionLine> neighbors = problem.getNeighbors(state);
            allNeighbors.insert(allNeighbors.end(), neighbors.begin(), neighbors.end());
        }
        
        // Если соседей нет, выходим
        if (allNeighbors.empty()) {
            break;
        }
        
        // Сортируем соседей по качеству (лучшие первыми)
        std::sort(allNeighbors.begin(), allNeighbors.end(),
            [&problem](const ProductionLine& a, const ProductionLine& b) {
                return problem.evaluate(a) < problem.evaluate(b);
            });
        
        // Выбираем лучшие beamWidth состояний
        bestStates.clear();
        int count = std::min(beamWidth, static_cast<int>(allNeighbors.size()));
        for (int i = 0; i < count; ++i) {
            bestStates.push_back(allNeighbors[i]);
        }
        
        // Обновляем лучшее значение целевой функции
        double currentBest = problem.evaluate(bestStates[0]);
        if (currentBest < bestFitness) {
            bestFitness = currentBest;
        }
        
        // Проверяем условие остановки (если улучшений нет)
        if (bestStates.size() == 1) {
            break;
        }
    }
    
    // Возвращаем лучшее найденное состояние
    if (!bestStates.empty()) {
        return bestStates[0];
    }
    
    return problem.getInitialState();
}

/**
 * @brief Получить количество выполненных итераций из последнего запуска
 * @return Количество итераций
 */
int BeamSearchSolver::getIterationsCount() const {
    return iterationsCount;
}

/**
 * @brief Получить значение целевой функции из последнего запуска
 * @return Лучшее значение целевой функции
 */
double BeamSearchSolver::getBestFitness() const {
    return bestFitness;
}