#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <fstream>
using namespace std;

double sphere_function(const vector<double>& x, vector<double> preyCoordinate) {
    double distance = 0.0;
    double x_dist = (x[0] -  preyCoordinate[0]) * (x[0] -  preyCoordinate[0]);
    double y_dist = (x[1] -  preyCoordinate[1]) * (x[1] -  preyCoordinate[1]);

    double ans = sqrt(x_dist + y_dist);
    return ans;
}

double random_double(double min, double max) {
    return min + static_cast<double>(rand()) / RAND_MAX * (max - min);
}

int main() {
    srand(static_cast<unsigned>(time(0)));


    int dim = 2;
    int num_wolves = 30;
    int max_iter = 500;
    double bound_min = -5.0;
    double bound_max = 5.0;
    vector<double> preyCoordinate = {4,4};


    vector<vector<double>> positions(num_wolves, vector<double>(dim));
    for (int i = 0; i < num_wolves; i++) {
        for (int j = 0; j < dim; j++) {
            positions[i][j] = random_double(bound_min, bound_max);
        }
    }

    vector<double> alpha_pos(dim, 0.0), beta_pos(dim, 0.0), delta_pos(dim, 0.0);
    double alpha_score = numeric_limits<double>::max();
    double beta_score = numeric_limits<double>::max();
    double delta_score = numeric_limits<double>::max();

    ofstream csv_file("gwo_convergence.csv");
    csv_file << "Iteration,Best_Fitness,Alpha_X,Alpha_Y\n";


    for (int iter = 0; iter < max_iter; iter++) {

        for (int i = 0; i < num_wolves; i++) {
            double fitness = sphere_function(positions[i], preyCoordinate);

            if (fitness < alpha_score) {
                delta_score = beta_score;
                delta_pos = beta_pos;
                beta_score = alpha_score;
                beta_pos = alpha_pos;
                alpha_score = fitness;
                alpha_pos = positions[i];
            } else if (fitness < beta_score) {
                delta_score = beta_score;
                delta_pos = beta_pos;
                beta_score = fitness;
                beta_pos = positions[i];
            } else if (fitness < delta_score) {
                delta_score = fitness;
                delta_pos = positions[i];
            }
        }
        csv_file << iter + 1 << "," << alpha_score << "," 
                 << alpha_pos[0] << "," << alpha_pos[1] << "\n";

        double a = 2.0 - iter * (2.0 / max_iter);


        for (int i = 0; i < num_wolves; i++) {
            for (int j = 0; j < dim; j++) {
 
                double r1 = random_double(0.0, 1.0);
                double r2 = random_double(0.0, 1.0);
                double A1 = 2.0 * a * r1 - a;
                double C1 = 2.0 * r2;
                double D_alpha = abs(C1 * alpha_pos[j] - positions[i][j]);
                double X1 = alpha_pos[j] - A1 * D_alpha;

                r1 = random_double(0.0, 1.0);
                r2 = random_double(0.0, 1.0);
                double A2 = 2.0 * a * r1 - a;
                double C2 = 2.0 * r2;
                double D_beta = abs(C2 * beta_pos[j] - positions[i][j]);
                double X2 = beta_pos[j] - A2 * D_beta;

   
                r1 = random_double(0.0, 1.0);
                r2 = random_double(0.0, 1.0);
                double A3 = 2.0 * a * r1 - a;
                double C3 = 2.0 * r2;
                double D_delta = abs(C3 * delta_pos[j] - positions[i][j]);
                double X3 = delta_pos[j] - A3 * D_delta;

                positions[i][j] = (X1 + X2 + X3) / 3.0;

                if (positions[i][j] < bound_min) positions[i][j] = bound_min;
                if (positions[i][j] > bound_max) positions[i][j] = bound_max;
            }
        }
    }

    csv_file.close();
    cout << "Best position: (" << alpha_pos[0] << ", " << alpha_pos[1] << ")\n";
    cout << "Best fitness: " << alpha_score << "\n";

    return 0;
}
