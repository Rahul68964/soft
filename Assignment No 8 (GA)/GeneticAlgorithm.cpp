#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <limits>
using namespace std;

// Objective function: minimize f(x) = x^2
double objectiveFunction(double x) {
    return x * x;
}

// Fitness function (higher fitness = better)
double fitnessFunction(double x) {
    return 1.0 / (1.0 + objectiveFunction(x)); // inverse since we minimize
}

// Generate random number in given range
double randInRange(double min, double max) {
    return min + (max - min) * ((double)rand() / RAND_MAX);
}

int main() {
    srand(time(0));

    // --- GA Parameters ---
    const int POP_SIZE = 20;
    const int MAX_GEN = 100;
    const double CROSSOVER_RATE = 0.8;
    const double MUTATION_RATE = 0.1;
    const double X_MIN = -10.0, X_MAX = 10.0;

    vector<double> population(POP_SIZE);
    vector<double> fitness(POP_SIZE);

    // --- Initialize population randomly ---
    for (int i = 0; i < POP_SIZE; i++)
        population[i] = randInRange(X_MIN, X_MAX);

    double bestIndividual = population[0];
    double bestFitness = fitnessFunction(bestIndividual);

    // --- Main GA Loop ---
    for (int gen = 0; gen < MAX_GEN; gen++) {
        // Evaluate fitness
        for (int i = 0; i < POP_SIZE; i++) {
            fitness[i] = fitnessFunction(population[i]);
            if (fitness[i] > bestFitness) {
                bestFitness = fitness[i];
                bestIndividual = population[i];
            }
        }

        // --- Selection (Roulette Wheel) ---
        vector<double> newPopulation;
        double totalFitness = 0.0;
        for (double f : fitness) totalFitness += f;

        for (int i = 0; i < POP_SIZE; i++) {
            double r = randInRange(0, totalFitness);
            double runningSum = 0.0;
            for (int j = 0; j < POP_SIZE; j++) {
                runningSum += fitness[j];
                if (runningSum >= r) {
                    newPopulation.push_back(population[j]);
                    break;
                }
            }
        }

        // --- Crossover (Single-point / Arithmetic) ---
        for (int i = 0; i < POP_SIZE; i += 2) {
            if (((double)rand() / RAND_MAX) < CROSSOVER_RATE) {
                double alpha = randInRange(0, 1);
                double parent1 = newPopulation[i];
                double parent2 = newPopulation[(i + 1) % POP_SIZE];
                double child1 = alpha * parent1 + (1 - alpha) * parent2;
                double child2 = alpha * parent2 + (1 - alpha) * parent1;
                newPopulation[i] = child1;
                newPopulation[(i + 1) % POP_SIZE] = child2;
            }
        }

        // --- Mutation ---
        for (int i = 0; i < POP_SIZE; i++) {
            if (((double)rand() / RAND_MAX) < MUTATION_RATE) {
                newPopulation[i] += randInRange(-1, 1);
                if (newPopulation[i] < X_MIN) newPopulation[i] = X_MIN;
                if (newPopulation[i] > X_MAX) newPopulation[i] = X_MAX;
            }
        }

        // Replace old population
        population = newPopulation;

        cout << "Generation " << gen + 1 
             << " | Best x = " << bestIndividual
             << " | f(x) = " << objectiveFunction(bestIndividual) << endl;
    }

    cout << "\nBest solution found:\n";
    cout << "x = " << bestIndividual << endl;
    cout << "f(x) = " << objectiveFunction(bestIndividual) << endl;

    return 0;
}
