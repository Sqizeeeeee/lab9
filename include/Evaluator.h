#ifndef EVALUATOR_H
#define EVALUATOR_H

#include "ProductionLine.h"

/**
 * @brief Класс для оценки качества балансировки производственной линии
 * 
 * Предоставляет статические методы для вычисления различных метрик
 * качества распределения операций по станкам.
 */
class Evaluator {
public:
    /**
     * @brief Вычислить время выполнения всей линии (максимальную загрузку)
     * @param line Производственная линия для оценки
     * @return Время выполнения (максимальная загрузка среди станков)
     */
    static int calculateMakespan(const ProductionLine& line);
    
    /**
     * @brief Вычислить дисперсию загрузки между станками
     * @param line Производственная линия для оценки
     * @return Дисперсия загрузки станков
     */
    static double calculateLoadVariance(const ProductionLine& line);
    
    /**
     * @brief Вычислить стандартное отклонение загрузки
     * @param line Производственная линия для оценки
     * @return Стандартное отклонение загрузки станков
     */
    static double calculateLoadStdDev(const ProductionLine& line);
    
    /**
     * @brief Вычислить коэффициент вариации загрузки
     * @param line Производственная линия для оценки
     * @return Коэффициент вариации (стандартное отклонение / среднее значение)
     */
    static double calculateCoefficientOfVariation(const ProductionLine& line);
    
    /**
     * @brief Вычислить эффективность балансировки линии
     * @param line Производственная линия для оценки
     * @return Эффективность балансировки (0-1, где 1 - идеальная балансировка)
     */
    static double calculateBalanceEfficiency(const ProductionLine& line);
    
    /**
     * @brief Проверить, является ли распределение допустимым
     * @param line Производственная линия для проверки
     * @param totalOperations Общее количество операций, которые должны быть распределены
     * @return true если распределение допустимо, false иначе
     */
    static bool isValidDistribution(const ProductionLine& line, int totalOperations);

private:
    /**
     * @brief Вычислить среднюю загрузку станков
     * @param line Производственная линия для оценки
     * @return Средняя загрузка станков
     */
    static double calculateAverageLoad(const ProductionLine& line);
};

#endif