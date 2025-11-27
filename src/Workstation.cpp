#include "../include/Workstation.h"
#include <algorithm>

/**
 * @brief Конструктор станка
 * @param id Уникальный идентификатор станка
 */
Workstation::Workstation(int id) 
    : id(id), cachedTotalLoad(0), isCacheValid(false) {}

/**
 * @brief Получить идентификатор станка
 * @return Уникальный идентификатор станка
 */
int Workstation::getId() const {
    return id;
}

/**
 * @brief Добавить операцию на станок
 * @param operation Операция для добавления
 */
void Workstation::addOperation(const Operation& operation) {
    operations.push_back(operation);
    isCacheValid = false; // Инвалидируем кэш при изменении операций
}

/**
 * @brief Удалить операцию со станка
 * @param operationId Идентификатор операции для удаления
 * @return true если операция была найдена и удалена, false иначе
 */
bool Workstation::removeOperation(int operationId) {
    auto it = std::find_if(operations.begin(), operations.end(),
        [operationId](const Operation& op) {
            return op.getId() == operationId;
        });
    
    if (it != operations.end()) {
        operations.erase(it);
        isCacheValid = false; // Инвалидируем кэш при изменении операций
        return true;
    }
    return false;
}

/**
 * @brief Получить список операций на станке
 * @return Константная ссылка на вектор операций
 */
const std::vector<Operation>& Workstation::getOperations() const {
    return operations;
}

/**
 * @brief Вычислить общую загрузку станка
 * @return Суммарное время выполнения всех операций на станке
 */
int Workstation::calculateTotalLoad() const {
    if (!isCacheValid) {
        cachedTotalLoad = 0;
        for (const auto& operation : operations) {
            cachedTotalLoad += operation.getDuration();
        }
        isCacheValid = true;
    }
    return cachedTotalLoad;
}

/**
 * @brief Очистить все операции со станка
 */
void Workstation::clearOperations() {
    operations.clear();
    isCacheValid = false;
}