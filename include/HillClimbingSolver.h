#ifndef HILL_CLIMBING_SOLVER_H
#define HILL_CLIMBING_SOLVER_H

#include "BalanceProblem.h"
#include "ProductionLine.h"

/**
 * @brief Реализация алгоритма восхождения на холм для балансировки производственной линии
 * 
 * Алгоритм начинает со случайного решения и на каждом шаге переходит к лучшему
 * соседнему решению. Легко застревает в локальных оптимумах, но быстро сходится.
 */
class HillClimbingSolver {
public:
    /**
     * @brief Конструктор решателя
     * @param maxIterations Максимальное количество итераций алгоритма
     * @param maxPlateauSteps Максимальное количество шагов без улучшения
     */
    HillClimbingSolver(int maxIterations = 1000, int maxPlateauSteps = 100);
    
    /**
     * @brief Решить задачу балансировки методом восхождения на холм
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
    int maxIterations;      ///< @brief Максимальное количество итераций
    int maxPlateauSteps;    ///< @brief Максимальное количество шагов без улучшения
    int iterationsCount;    ///< @brief Счетчик выполненных итераций
    double bestFitness;     ///< @brief Лучшее значение целевой функции
};

#endif