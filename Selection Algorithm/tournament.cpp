#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// Example fitness function (higher = better)
double fitness(double x) {
    return 1.0 / (1.0 + x * x); // minimize f(x) = x²
}

// Perform Tournament Selection
double tournamentSelection(const vector<double>& population, int tournamentSize) {
    int n = population.size();
    double best = 0;
    bool first = true;

    for (int i = 0; i < tournamentSize; i++) {
        int randIndex = rand() % n;
        double candidate = population[randIndex];
        if (first || fitness(candidate) > fitness(best)) {
            best = candidate;
            first = false;
        }
    }
    return best; // Return the fittest from the tournament
}

int main() {
    srand(time(0));

    // Example population (values representing candidate solutions)
    vector<double> population = { -5.2, -1.0, 0.3, 2.5, 4.8, -3.3, 1.2 };

    int tournamentSize = 3; // number of individuals competing in each tournament

    // Select one parent using tournament selection
    double selectedParent = tournamentSelection(population, tournamentSize);

    cout << "Selected Parent: " << selectedParent << endl;
    cout << "Fitness: " << fitness(selectedParent) << endl;

    return 0;
}
