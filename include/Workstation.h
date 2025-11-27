#ifndef WORKSTATION_H
#define WORKSTATION_H

#include <vector>
#include "Operation.h"

/**
 * @brief Класс, представляющий рабочий станок на производственной линии
 * 
 * Станок содержит набор операций, назначенных для выполнения на нем.
 * Отслеживает общую загрузку (суммарное время выполнения всех операций).
 */
class Workstation {
public:
    /**
     * @brief Конструктор станка
     * @param id Уникальный идентификатор станка
     */
    Workstation(int id);
    
    /**
     * @brief Получить идентификатор станка
     * @return Уникальный идентификатор станка
     */
    int getId() const;
    
    /**
     * @brief Добавить операцию на станок
     * @param operation Операция для добавления
     */
    void addOperation(const Operation& operation);
    
    /**
     * @brief Удалить операцию со станка
     * @param operationId Идентификатор операции для удаления
     * @return true если операция была найдена и удалена, false иначе
     */
    bool removeOperation(int operationId);
    
    /**
     * @brief Получить список операций на станке
     * @return Константная ссылка на вектор операций
     */
    const std::vector<Operation>& getOperations() const;
    
    /**
     * @brief Вычислить общую загрузку станка
     * @return Суммарное время выполнения всех операций на станке
     */
    int calculateTotalLoad() const;
    
    /**
     * @brief Очистить все операции со станка
     */
    void clearOperations();

private:
    int id;                             ///< @brief Уникальный идентификатор станка
    std::vector<Operation> operations;  ///< @brief Вектор операций, назначенных станку
    mutable int cachedTotalLoad;        ///< @brief Кэшированное значение общей загрузки
    mutable bool isCacheValid;          ///< @brief Флаг валидности кэша
};

#endif