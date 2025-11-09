#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

const int NUM_NODES = 4;
const int NUM_ANTS = 10;
const int MAX_ITERS = 100;
const double RHO = 0.5;  
const double Q = 100;

int graph[NUM_NODES][NUM_NODES] = {
    {0, 2, 2, 5},
    {2, 0, 3, 3},
    {2, 3, 0, 1},
    {5, 3, 1, 0}
};
double pheromone[NUM_NODES][NUM_NODES];
double heuristic[NUM_NODES][NUM_NODES];

struct Ant {
    vector<int> tour;
    bool visited[NUM_NODES];
    double tour_length;

    void init() {
        tour.clear();
        for (int i = 0; i < NUM_NODES; i++) {
            visited[i] = false;
        }
        tour_length = 0;
    }

    void visitNode(int node) {
        tour.push_back(node);
        visited[node] = true;
    }

    bool visitedNode(int node) {
        return visited[node];
    }
};

int selectNextNode(Ant &ant, int current) {
    double sum = 0;
    double prob[NUM_NODES];
    for (int i = 0; i < NUM_NODES; i++) {
        if (!ant.visitedNode(i)) {
            prob[i] = pheromone[current][i] * heuristic[current][i];
            sum += prob[i];
        } else {
            prob[i] = 0;
        }
    }
    if (sum == 0) return -1;
    double threshold = ((double) rand() / RAND_MAX) * sum;
    double running_sum = 0;
    for (int i = 0; i < NUM_NODES; i++) {
        running_sum += prob[i];
        if (running_sum >= threshold) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    for (int i = 0; i < NUM_NODES; i++) {
        for (int j = 0; j < NUM_NODES; j++) {
            pheromone[i][j] = 1.0;
            if (graph[i][j] == 0)
                heuristic[i][j] = 0;
            else
                heuristic[i][j] = 1.0 / graph[i][j];
        }
    }

    ofstream outFile("aco_iterations.csv");
    outFile << "iteration,best_length" << endl;

    double best_length = 1e9;
    vector<int> best_tour;

    for (int iter = 0; iter < MAX_ITERS; iter++) {
        vector<Ant> ants(NUM_ANTS);
        for (int k = 0; k < NUM_ANTS; k++) {
            ants[k].init();
            ants[k].visitNode(rand() % NUM_NODES);
        }

        
        for (int step = 1; step < NUM_NODES; step++) {
            for (int k = 0; k < NUM_ANTS; k++) {
                int current = ants[k].tour.back();
                int next = selectNextNode(ants[k], current);
                if (next != -1) {
                    ants[k].visitNode(next);
                }
            }
        }

        for (int k = 0; k < NUM_ANTS; k++) {
            double length = 0;
            for (int i = 1; i < NUM_NODES; i++) {
                length += graph[ants[k].tour[i - 1]][ants[k].tour[i]];
            }
            length += graph[ants[k].tour.back()][ants[k].tour[0]]; // Return to start
            ants[k].tour_length = length;
            if (length < best_length) {
                best_length = length;
                best_tour = ants[k].tour;
            }
        }

        
        for (int i = 0; i < NUM_NODES; i++) {
            for (int j = 0; j < NUM_NODES; j++) {
                pheromone[i][j] *= (1 - RHO);
            }
        }

        for (int k = 0; k < NUM_ANTS; k++) {
            double contribution = Q / ants[k].tour_length;
            for (int i = 1; i < NUM_NODES; i++) {
                pheromone[ants[k].tour[i-1]][ants[k].tour[i]] += contribution;
                pheromone[ants[k].tour[i]][ants[k].tour[i-1]] += contribution;
            }
            pheromone[ants[k].tour.back()][ants[k].tour[0]] += contribution;
            pheromone[ants[k].tour[0]][ants[k].tour.back()] += contribution;
        }

        outFile << iter + 1 << "," << best_length << endl;
    }

    outFile.close();
    
    cout << "Best path length: " << best_length << endl;
    cout << "Best path: ";
    for (int i : best_tour) {
        cout << i << " ";
    }
    cout << endl;
    return 0;
}
