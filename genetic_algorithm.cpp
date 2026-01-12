//
// Created by Alexey Yevtushenko on 2026-01-03.
//

/*
 * Генетичний алгоритм для задачі математичного програмування
 *
 * Задача (варіант 5):
 * f = x₁ * x₂ → max
 *
 * Обмеження:
 * 6x₁ + 4x₂ ≥ 12
 * 2x₁ + 3x₂ ≤ 24
 * -3x₁ + 4x₂ ≤ 12
 * x₁ ≥ 0, x₂ ≥ 0
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

// Параметри генетичного алгоритму
const int POPULATION_SIZE = 1000;
const int MAX_GENERATIONS = 100;
const double MUTATION_RATE = 0.1;
const double CROSSOVER_RATE = 0.8;

// Межі змінних
const double X_MIN = 0.0;
const double X_MAX = 12.0;

// Хромосома (індивідуум)
struct Chromosome {
    double x1, x2;  // гени
    double fitness; // значення фітнес-функції
    bool feasible;  // чи задовольняє обмеженням
};

// Генерація випадкового числа в діапазоні [min, max]
double randomDouble(double min, double max) {
    return min + (double)rand() / RAND_MAX * (max - min);
}

// Перевірка обмежень (пристосованість)
bool checkConstraints(double x1, double x2) {
    if (x1 < 0 || x2 < 0) return false;
    if (6*x1 + 4*x2 < 12) return false;   // 6x₁ + 4x₂ ≥ 12
    if (2*x1 + 3*x2 > 24) return false;   // 2x₁ + 3x₂ ≤ 24
    if (-3*x1 + 4*x2 > 12) return false;  // -3x₁ + 4x₂ ≤ 12
    return true;
}

// Фітнес-функція f = x₁ * x₂
double fitnessFunction(double x1, double x2) {
    return x1 * x2;
}

// Створення початкової популяції
vector<Chromosome> initPopulation() {
    vector<Chromosome> population;

    for (int i = 0; i < POPULATION_SIZE; i++) {
        Chromosome ch;
        ch.x1 = randomDouble(X_MIN, X_MAX);
        ch.x2 = randomDouble(X_MIN, X_MAX);
        ch.feasible = checkConstraints(ch.x1, ch.x2);
        ch.fitness = ch.feasible ? fitnessFunction(ch.x1, ch.x2) : -1e9;
        population.push_back(ch);
    }

    return population;
}

// Селекція (турнірний відбір)
Chromosome tournamentSelection(const vector<Chromosome>& population) {
    int idx1 = rand() % population.size();
    int idx2 = rand() % population.size();
    return population[idx1].fitness > population[idx2].fitness ?
           population[idx1] : population[idx2];
}

// Схрещування (одноточкове)
pair<Chromosome, Chromosome> crossover(const Chromosome& p1, const Chromosome& p2) {
    Chromosome c1, c2;

    if (randomDouble(0, 1) < CROSSOVER_RATE) {
        double alpha = randomDouble(0, 1);
        c1.x1 = alpha * p1.x1 + (1 - alpha) * p2.x1;
        c1.x2 = alpha * p1.x2 + (1 - alpha) * p2.x2;
        c2.x1 = (1 - alpha) * p1.x1 + alpha * p2.x1;
        c2.x2 = (1 - alpha) * p1.x2 + alpha * p2.x2;
    } else {
        c1 = p1;
        c2 = p2;
    }

    return {c1, c2};
}

// Мутація
void mutate(Chromosome& ch) {
    if (randomDouble(0, 1) < MUTATION_RATE) {
        ch.x1 += randomDouble(-1, 1);
        ch.x1 = max(X_MIN, min(X_MAX, ch.x1));
    }
    if (randomDouble(0, 1) < MUTATION_RATE) {
        ch.x2 += randomDouble(-1, 1);
        ch.x2 = max(X_MIN, min(X_MAX, ch.x2));
    }
}

// Оновлення фітнесу
void updateFitness(Chromosome& ch) {
    ch.feasible = checkConstraints(ch.x1, ch.x2);
    ch.fitness = ch.feasible ? fitnessFunction(ch.x1, ch.x2) : -1e9;
}

// Пошук найкращого індивідуума
Chromosome findBest(const vector<Chromosome>& population) {
    Chromosome best = population[0];
    for (const auto& ch : population) {
        if (ch.feasible && ch.fitness > best.fitness) {
            best = ch;
        }
    }
    return best;
}

// Головний генетичний алгоритм
Chromosome geneticAlgorithm() {
    // Ініціалізація
    vector<Chromosome> population = initPopulation();
    Chromosome bestEver = findBest(population);

    cout << "Початкова популяція: " << POPULATION_SIZE << " хромосом" << endl;
    cout << "Максимум поколінь: " << MAX_GENERATIONS << endl;
    cout << "\nЕволюція:" << endl;

    // Еволюційний цикл
    for (int gen = 0; gen < MAX_GENERATIONS; gen++) {
        vector<Chromosome> newPopulation;

        // Елітизм - зберігаємо найкращого
        newPopulation.push_back(findBest(population));

        // Створення нової популяції
        while (newPopulation.size() < POPULATION_SIZE) {
            // Селекція батьків
            Chromosome p1 = tournamentSelection(population);
            Chromosome p2 = tournamentSelection(population);

            // Схрещування
            auto [c1, c2] = crossover(p1, p2);

            // Мутація
            mutate(c1);
            mutate(c2);

            // Оновлення фітнесу
            updateFitness(c1);
            updateFitness(c2);

            newPopulation.push_back(c1);
            if (newPopulation.size() < POPULATION_SIZE) {
                newPopulation.push_back(c2);
            }
        }

        population = newPopulation;

        Chromosome currentBest = findBest(population);
        if (currentBest.fitness > bestEver.fitness) {
            bestEver = currentBest;
        }

        // Виведення прогресу
        if ((gen + 1) % 20 == 0 || gen == 0) {
            cout << "  Покоління " << gen + 1 << ": f = " << currentBest.fitness
                 << " (x1=" << currentBest.x1 << ", x2=" << currentBest.x2 << ")" << endl;
        }
    }

    return bestEver;
}

static void run_genetic_algorithm() {
    srand(time(NULL));

    cout << "========================================" << endl;
    cout << "ГЕНЕТИЧНИЙ АЛГОРИТМ" << endl;
    cout << "========================================" << endl;
    cout << "\nЗадача:" << endl;
    cout << "  f = x₁ * x₂ → max" << endl;
    cout << "\nОбмеження:" << endl;
    cout << "  6x₁ + 4x₂ ≥ 12" << endl;
    cout << "  2x₁ + 3x₂ ≤ 24" << endl;
    cout << "  -3x₁ + 4x₂ ≤ 12" << endl;
    cout << "  x₁ ≥ 0, x₂ ≥ 0" << endl;
    cout << "\n========================================\n" << endl;

    Chromosome result = geneticAlgorithm();

    cout << "\n========================================" << endl;
    cout << "РЕЗУЛЬТАТ" << endl;
    cout << "========================================" << endl;
    cout << "  x₁ = " << result.x1 << endl;
    cout << "  x₂ = " << result.x2 << endl;
    cout << "  f(x₁, x₂) = " << result.fitness << endl;

    cout << "\nПеревірка обмежень:" << endl;
    cout << "  6x₁ + 4x₂ = " << 6*result.x1 + 4*result.x2 << " ≥ 12: "
         << (6*result.x1 + 4*result.x2 >= 12 ? "OK" : "FAIL") << endl;
    cout << "  2x₁ + 3x₂ = " << 2*result.x1 + 3*result.x2 << " ≤ 24: "
         << (2*result.x1 + 3*result.x2 <= 24 ? "OK" : "FAIL") << endl;
    cout << "  -3x₁ + 4x₂ = " << -3*result.x1 + 4*result.x2 << " ≤ 12: "
         << (-3*result.x1 + 4*result.x2 <= 12 ? "OK" : "FAIL") << endl;
}

