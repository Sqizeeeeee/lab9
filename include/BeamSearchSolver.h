#ifndef BEAM_SEARCH_SOLVER_H
#define BEAM_SEARCH_SOLVER_H

#include "BalanceProblem.h"
#include "ProductionLine.h"
#include <vector>

/**
 * @brief Реализация алгоритма поиска по лучу для балансировки производственной линии
 * 
 * Алгоритм сохраняет несколько лучших состояний на каждом шаге (ширина луча - beamWidth)
 * и развивает их параллельно. Способен находить глобально оптимальные решения.
 */
class BeamSearchSolver {
public:
    /**
     * @brief Конструктор решателя
     * @param beamWidth Ширина луча (количество сохраняемых состояний на каждом шаге)
     * @param maxIterations Максимальное количество итераций алгоритма
     */
    BeamSearchSolver(int beamWidth = 10, int maxIterations = 2000);
    
    /**
     * @brief Решить задачу балансировки методом поиска по лучу
     * @param problem Задача балансировки для решения
     * @return Найденное решение (производственная линия)
     */
    ProductionLine solve(const BalanceProblem& problem);
    
    /**
     * @brief Получить количество выполненных итераций из последнего запуска
     * @return Количество итераций
     */
    int getIterationsCount() const;
    
    /**
     * @brief Получить значение целевой функции из последнего запуска
     * @return Лучшее значение целевой функции
     */
    double getBestFitness() const;

private:
    int beamWidth;          ///< @brief Ширина луча (β)
    int maxIterations;      ///< @brief Максимальное количество итераций
    int iterationsCount;    ///< @brief Счетчик выполненных итераций
    double bestFitness;     ///< @brief Лучшее значение целевой функции
};

#endif