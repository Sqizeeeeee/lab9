#ifndef SIMULATED_ANNEALING_SOLVER_H
#define SIMULATED_ANNEALING_SOLVER_H

#include "BalanceProblem.h"
#include "ProductionLine.h"

/**
 * @brief Реализация алгоритма имитации отжига для балансировки производственной линии
 * 
 * Алгоритм допускает переход к худшим решениям с определенной вероятностью,
 * что позволяет выходить из локальных оптимумов. Вероятность ухудшений уменьшается
 * со временем согласно расписанию температуры.
 */
class SimulatedAnnealingSolver {
public:
    /**
     * @brief Конструктор решателя
     * @param initialTemperature Начальная температура алгоритма
     * @param coolingRate Скорость охлаждения (коэффициент уменьшения температуры)
     * @param maxIterations Максимальное количество итераций алгоритма
     */
    SimulatedAnnealingSolver(double initialTemperature = 1000.0, 
                           double coolingRate = 0.95, 
                           int maxIterations = 1000);
    
    /**
     * @brief Решить задачу балансировки методом имитации отжига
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
    
    /**
     * @brief Получить текущую температуру (для тестирования)
     * @return Текущее значение температуры
     */
    double getCurrentTemperature() const;

private:
    /**
     * @brief Вычислить температуру по расписанию
     * @param iteration Номер текущей итерации
     * @return Значение температуры для данной итерации
     */
    double schedule(int iteration) const;
    
    double initialTemperature;  ///< @brief Начальная температура
    double coolingRate;         ///< @brief Скорость охлаждения
    int maxIterations;          ///< @brief Максимальное количество итераций
    int iterationsCount;        ///< @brief Счетчик выполненных итераций
    double bestFitness;         ///< @brief Лучшее значение целевой функции
    double currentTemperature;  ///< @brief Текущая температура
};

#endif