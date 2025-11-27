#include "../include/Operation.h"
#include "../include/Workstation.h"
#include "../include/ProductionLine.h"
#include "../include/BalanceProblem.h"
#include "../include/HillClimbingSolver.h"
#include "../include/BeamSearchSolver.h"
#include "../include/SimulatedAnnealingSolver.h"
#include "../include/Evaluator.h"
#include "../include/json.hpp"
#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>

using json = nlohmann::json;

/**
 * @brief Запускает один тест и выводит результаты
 */
void runTest(const json& testConfig, const json& algorithmParams) {
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "ТЕСТ: " << testConfig["name"] << std::endl;
    std::cout << "Описание: " << testConfig["description"] << std::endl;
    std::cout << std::string(80, '=') << std::endl;

    // Создаем операции из JSON
    std::vector<Operation> operations;
    for (const auto& op : testConfig["operations"]) {
        operations.push_back(Operation(op["id"], op["duration"]));
    }

    int numWorkstations = testConfig["workstations"];
    BalanceProblem problem(operations, numWorkstations);
    
    // Вычисляем идеальную загрузку
    int totalDuration = 0;
    for (const auto& op : operations) {
        totalDuration += op.getDuration();
    }
    int idealLoad = totalDuration / numWorkstations;
    
    std::cout << "Параметры задачи:" << std::endl;
    std::cout << "- Количество операций: " << operations.size() << std::endl;
    std::cout << "- Количество станков: " << numWorkstations << std::endl;
    std::cout << "- Суммарная длительность: " << totalDuration << std::endl;
    std::cout << "- Идеальная загрузка: " << idealLoad << std::endl;
    if (testConfig.contains("expected_optimal")) {
        std::cout << "- Ожидаемый оптимум: " << testConfig["expected_optimal"] << std::endl;
    }
    std::cout << std::endl;

    // Получаем параметры алгоритмов
    auto hcParams = algorithmParams["hill_climbing"];
    auto bsParams = algorithmParams["beam_search"]; 
    auto saParams = algorithmParams["simulated_annealing"];

    // Запускаем алгоритмы
    std::vector<std::pair<std::string, ProductionLine>> results;

    // Hill Climbing
    std::cout << "1. Hill Climbing:" << std::endl;
    auto start = std::chrono::high_resolution_clock::now();
    HillClimbingSolver hcSolver(hcParams["max_iterations"], hcParams["max_plateau_steps"]);
    ProductionLine hcSolution = hcSolver.solve(problem);
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::high_resolution_clock::now() - start);
    
    std::cout << "   Время: " << duration.count() << " мс, Итерации: " << hcSolver.getIterationsCount() << std::endl;
    std::cout << "   Makespan: " << Evaluator::calculateMakespan(hcSolution) 
              << ", Эффективность: " << Evaluator::calculateBalanceEfficiency(hcSolution) << std::endl;
    results.push_back({"Hill Climbing", hcSolution});

    // Beam Search
    std::cout << "2. Beam Search:" << std::endl;
    start = std::chrono::high_resolution_clock::now();
    BeamSearchSolver bsSolver(bsParams["beam_width"], bsParams["max_iterations"]);
    ProductionLine bsSolution = bsSolver.solve(problem);
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::high_resolution_clock::now() - start);
    
    std::cout << "   Время: " << duration.count() << " мс, Итерации: " << bsSolver.getIterationsCount() << std::endl;
    std::cout << "   Makespan: " << Evaluator::calculateMakespan(bsSolution)
              << ", Эффективность: " << Evaluator::calculateBalanceEfficiency(bsSolution) << std::endl;
    results.push_back({"Beam Search", bsSolution});

    // Simulated Annealing
    std::cout << "3. Simulated Annealing:" << std::endl;
    start = std::chrono::high_resolution_clock::now();
    SimulatedAnnealingSolver saSolver(saParams["initial_temperature"], 
                                    saParams["cooling_rate"], 
                                    saParams["max_iterations"]);
    ProductionLine saSolution = saSolver.solve(problem);
    duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::high_resolution_clock::now() - start);
    
    std::cout << "   Время: " << duration.count() << " мс, Итерации: " << saSolver.getIterationsCount() << std::endl;
    std::cout << "   Makespan: " << Evaluator::calculateMakespan(saSolution)
              << ", Эффективность: " << Evaluator::calculateBalanceEfficiency(saSolution) << std::endl;
    results.push_back({"Simulated Annealing", saSolution});

    // Находим лучшее решение
    auto bestSolution = std::min_element(results.begin(), results.end(),
        [](const auto& a, const auto& b) {
            return Evaluator::calculateMakespan(a.second) < Evaluator::calculateMakespan(b.second);
        });

    std::cout << "\nЛУЧШИЙ РЕЗУЛЬТАТ: " << bestSolution->first << std::endl;
    std::cout << "Makespan: " << Evaluator::calculateMakespan(bestSolution->second) << std::endl;

    // Выводим распределение для лучшего решения
    std::cout << "\nРаспределение операций:" << std::endl;
    const auto& workstations = bestSolution->second.getWorkstations();
    for (size_t i = 0; i < workstations.size(); ++i) {
        std::cout << "Станок " << i + 1 << " (загрузка: " << workstations[i].calculateTotalLoad() << "): ";
        for (const auto& op : workstations[i].getOperations()) {
            std::cout << "O" << op.getId() << "(" << op.getDuration() << ") ";
        }
        std::cout << std::endl;
    }
}

/**
 * @brief Основная функция запуска тестов
 */
int main() {
    std::cout << "=== СИСТЕМА ТЕСТИРОВАНИЯ БАЛАНСИРОВКИ ПРОИЗВОДСТВЕННОЙ ЛИНИИ ===" << std::endl;
    
    try {
        // Читаем конфигурацию тестов
        std::ifstream configFile("tests.json");
        if (!configFile.is_open()) {
            std::cerr << "Ошибка: Не удалось открыть файл tests.json" << std::endl;
            return 1;
        }
        
        json testConfig;
        configFile >> testConfig;
        configFile.close();

        // Запускаем все тесты
        for (const auto& test : testConfig["tests"]) {
            runTest(test, testConfig["algorithm_parameters"]);
        }

        std::cout << "\n" << std::string(80, '=') << std::endl;
        std::cout << "ВСЕ ТЕСТЫ ЗАВЕРШЕНЫ" << std::endl;
        std::cout << std::string(80, '=') << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}