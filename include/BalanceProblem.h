#ifndef BALANCE_PROBLEM_H
#define BALANCE_PROBLEM_H

#include <vector>
#include "ProductionLine.h"
#include "Operation.h"

/**
 * @brief Класс, представляющий задачу балансировки производственной линии
 * 
 * Содержит определение проблемы: список всех операций, количество станков,
 * и предоставляет методы для генерации начального состояния и соседних состояний.
 */
class BalanceProblem {
public:
    /**
     * @brief Конструктор задачи балансировки
     * @param operations Вектор всех операций для распределения
     * @param numWorkstations Количество рабочих станков на линии
     */
    BalanceProblem(const std::vector<Operation>& operations, int numWorkstations);
    
    /**
     * @brief Получить начальное состояние (случайное распределение операций)
     * @return Производственная линия со случайным распределением операций
     */
    ProductionLine getInitialState() const;
    
    /**
     * @brief Получить все соседние состояния от текущего
     * @param current Текущее состояние производственной линии
     * @return Вектор соседних состояний (все возможные перемещения одной операции)
     */
    std::vector<ProductionLine> getNeighbors(const ProductionLine& current) const;
    
    /**
     * @brief Получить случайное соседнее состояние
     * @param current Текущее состояние производственной линии
     * @return Случайное соседнее состояние
     */
    ProductionLine getRandomNeighbor(const ProductionLine& current) const;
    
    /**
     * @brief Оценить качество состояния (целевая функция)
     * @param state Состояние для оценки
     * @return Значение целевой функции (чем меньше, тем лучше)
     */
    double evaluate(const ProductionLine& state) const;
    
    /**
     * @brief Получить количество операций в задаче
     * @return Общее количество операций
     */
    int getNumOperations() const;
    
    /**
     * @brief Получить количество станков в задаче
     * @return Количество рабочих станков
     */
    int getNumWorkstations() const;
    
    /**
     * @brief Получить все операции задачи
     * @return Вектор всех операций
     */
    const std::vector<Operation>& getAllOperations() const;

private:
    std::vector<Operation> operations;      ///< @brief Все операции для распределения
    int numWorkstations;                    ///< @brief Количество рабочих станков
};

#endif