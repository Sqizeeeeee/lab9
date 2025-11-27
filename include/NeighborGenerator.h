#ifndef NEIGHBOR_GENERATOR_H
#define NEIGHBOR_GENERATOR_H

#include "ProductionLine.h"
#include <vector>

/**
 * @brief Класс для генерации соседних состояний производственной линии
 * 
 * Предоставляет различные стратегии генерации соседних решений
 * путем перемещения операций между станками.
 */
class NeighborGenerator {
public:
    /**
     * @brief Сгенерировать все возможные соседние состояния
     * @param current Текущее состояние производственной линии
     * @return Вектор всех соседних состояний (перемещение одной операции)
     */
    static std::vector<ProductionLine> generateAllNeighbors(const ProductionLine& current);
    
    /**
     * @brief Сгенерировать случайное соседнее состояние
     * @param current Текущее состояние производственной линии
     * @return Случайное соседнее состояние
     */
    static ProductionLine generateRandomNeighbor(const ProductionLine& current);
    
    /**
     * @brief Сгенерировать соседнее состояние перемещением операции
     * @param current Текущее состояние производственной линии
     * @param fromStation Индекс станка-источника
     * @param operationIndex Индекс операции на станке-источнике
     * @param toStation Индекс станка-назначения
     * @return Новое состояние после перемещения операции
     */
    static ProductionLine generateMoveNeighbor(const ProductionLine& current,
                                             int fromStation,
                                             int operationIndex,
                                             int toStation);
    
    /**
     * @brief Сгенерировать соседнее состояние обменом операций
     * @param current Текущее состояние производственной линии
     * @param station1 Индекс первого станка
     * @param op1Index Индекс операции на первом станке
     * @param station2 Индекс второго станка
     * @param op2Index Индекс операции на втором станке
     * @return Новое состояние после обмена операций
     */
    static ProductionLine generateSwapNeighbor(const ProductionLine& current,
                                             int station1,
                                             int op1Index,
                                             int station2,
                                             int op2Index);
    
    /**
     * @brief Получить количество возможных соседних состояний
     * @param current Текущее состояние производственной линии
     * @return Количество всех возможных соседних состояний
     */
    static int getNeighborsCount(const ProductionLine& current);

private:
    /**
     * @brief Проверить валидность индексов для генерации соседа
     * @param current Текущее состояние производственной линии
     * @param fromStation Индекс станка-источника
     * @param operationIndex Индекс операции
     * @param toStation Индекс станка-назначения
     * @return true если индексы валидны, false иначе
     */
    static bool isValidMove(const ProductionLine& current,
                          int fromStation,
                          int operationIndex,
                          int toStation);
};

#endif