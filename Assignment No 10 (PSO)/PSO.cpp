#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <fstream>

using namespace std;

double sphere_function(const vector<double>& x) {
    double ans = 100*(x[1] - x[0] * x[0])*(x[1] - x[0] * x[0]) + (1-x[0]) * (1-x[0]);
    return ans;
}

double random_double(double min, double max) {
    return min + static_cast<double>(rand()) / RAND_MAX * (max - min);
}

int main() {
    srand(static_cast<unsigned>(time(0)));

    const int dim = 2;
    const int num_particles = 30;
    const int max_iter = 100;
    const double w = 0.5; 
    const double c1 = 1.5; 
    const double c2 = 1.5; 
    const double bound_min = -10.0;
    const double bound_max = 10.0;

    vector<vector<double>> x(num_particles, vector<double>(dim));
    vector<vector<double>> v(num_particles, vector<double>(dim, 0.0));
    vector<vector<double>> pbest = x;
    vector<double> pbest_scores(num_particles, numeric_limits<double>::max());

    for (int i = 0; i < num_particles; ++i) {
        for (int d = 0; d < dim; ++d) {
            x[i][d] = random_double(bound_min, bound_max);
            pbest[i][d] = x[i][d];
        }
        pbest_scores[i] = sphere_function(x[i]);
    }

    int gbest_idx = 0;
    double gbest_score = pbest_scores[0];
    for (int i = 1; i < num_particles; ++i) {
        if (pbest_scores[i] < gbest_score) {
            gbest_score = pbest_scores[i];
            gbest_idx = i;
        }
    }

    ofstream file("pso_data.csv");
    file << "iteration,particle,x,y,score\n";
    for (int iter = 0; iter < max_iter; ++iter) {
        for (int i = 0; i < num_particles; ++i) {
            for (int d = 0; d < dim; ++d) {
                double r1 = random_double(0.0, 1.0);
                double r2 = random_double(0.0, 1.0);
                
                v[i][d] = w * v[i][d] + 
                         c1 * r1 * (pbest[i][d] - x[i][d]) + 
                         c2 * r2 * (pbest[gbest_idx][d] - x[i][d]);

                x[i][d] += v[i][d];

                if (x[i][d] < bound_min) x[i][d] = bound_min;
                if (x[i][d] > bound_max) x[i][d] = bound_max;
            }

            double score = sphere_function(x[i]);
            
            if (score < pbest_scores[i]) {
                pbest_scores[i] = score;
                pbest[i] = x[i];
            }

            if (score < gbest_score) {
                gbest_score = score;
                gbest_idx = i;
            }
             file << iter << "," << i << "," << x[i][0] << "," 
             << x[i][1] << "," << sphere_function(x[i]) << "\n";
        }
    }
    file.close();

    cout << "Best position: (" << pbest[gbest_idx][0] << ", " 
         << pbest[gbest_idx][1] << ")" << endl;
    cout << "Best value: " << gbest_score << endl;

    return 0;
}
