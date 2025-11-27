#include "../include/Operation.h"

/**
 * @brief Конструктор операции
 * @param id Уникальный идентификатор операции
 * @param duration Время выполнения операции
 */
Operation::Operation(int id, int duration) : id(id), duration(duration) {}

/**
 * @brief Получить идентификатор операции
 * @return Уникальный идентификатор операции
 */
int Operation::getId() const {
    return id;
}

/**
 * @brief Получить длительность операции
 * @return Время выполнения операции
 */
int Operation::getDuration() const {
    return duration;
}

/**
 * @brief Установить новую длительность операции
 * @param newDuration Новая длительность операции
 */
void Operation::setDuration(int newDuration) {
    duration = newDuration;
}