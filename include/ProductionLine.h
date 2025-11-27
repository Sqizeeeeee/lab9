#ifndef PRODUCTION_LINE_H
#define PRODUCTION_LINE_H

#include <vector>
#include "Workstation.h"

/**
 * @brief Класс, представляющий всю производственную линию
 * 
 * Производственная линия состоит из нескольких рабочих станков
 * и представляет текущее распределение операций между ними.
 * Отвечает за вычисление метрик качества балансировки.
 */
class ProductionLine {
public:
    /**
     * @brief Конструктор производственной линии
     * @param workstations Вектор рабочих станций для инициализации
     */
    ProductionLine(const std::vector<Workstation>& workstations = {});
    
    /**
     * @brief Получить список всех станков на линии
     * @return Константная ссылка на вектор станков
     */
    const std::vector<Workstation>& getWorkstations() const;
    
    /**
     * @brief Добавить станок на производственную линию
     * @param workstation Станок для добавления
     */
    void addWorkstation(const Workstation& workstation);
    
    /**
     * @brief Получить станок по индексу
     * @param index Индекс станка
     * @return Ссылка на станок
     */
    Workstation& getWorkstation(int index);
    
    /**
     * @brief Вычислить общую загрузку линии (максимальную загрузку среди станков)
     * @return Максимальное время загрузки среди всех станков
     */
    int calculateMakespan() const;
    
    /**
     * @brief Вычислить дисперсию загрузки между станками
     * @return Значение дисперсии загрузки
     */
    double calculateLoadVariance() const;
    
    /**
     * @brief Вычислить целевую функцию для оптимизации
     * @return Значение целевой функции (чем меньше, тем лучше балансировка)
     */
    double calculateFitness() const;
    
    /**
     * @brief Проверить, что все операции распределены корректно
     * @param totalOperations Общее количество операций, которые должны быть распределены
     * @return true если распределение корректно, false иначе
     */
    bool isValid(int totalOperations) const;

private:
    std::vector<Workstation> workstations;  ///< @brief Вектор рабочих станков на линии
};

#endif