#include<vector>
#include<iostream>
#include<ctime>
#include<limits>
using namespace std;


double rosenbroke_function(vector<double>x){
    double ans = x[0]*x[0];
    return ans;
}

double generateRandomNumber(double min, double max){
    return min + (double(rand())/RAND_MAX) * (max-min);
}

int main(){
    srand(time(0));
    int num = 30;
    int dim = 2;
    double w = 0.5;
    double c1 = 1.5;
    double c2 = 1.5;

    vector<vector<double>>x(num, vector<double>(dim));
    vector<vector<double>>v(num, vector<double>(dim, 0.0));
    vector<vector<double>>pbest(num, vector<double>(dim));
    vector<double>pbest_Score(num, numeric_limits<double>::max());
    
    
    
    for(int i=0; i<num; i++){
        x[i][0] = generateRandomNumber(-5, 5);
        x[i][1] = generateRandomNumber(-5, 5);

        pbest[i][0] = x[i][0]; 
        pbest[i][1] = x[i][1]; 

        pbest_Score[i] = rosenbroke_function(x[i]);

    }
    double global_best=pbest_Score[0];
    int globalbest_idx=0;

    for(int i=1; i<num; i++){
        if(pbest_Score[i]<global_best){
            global_best = pbest_Score[i];
            globalbest_idx = i;
        }
    }

    for(int iter = 0; iter<100; iter++){
        for(int i=0; i<num; i++){
            for(int j=0; j<2; j++){
                double r1 = generateRandomNumber(0,1);
                double r2 = generateRandomNumber(0,1);

                v[i][j] = w*v[i][j] + 
                          r1*c1*(pbest[i][j] - x[i][j]) +
                          r2*c2*(pbest[globalbest_idx][j] - x[i][j]);

                x[i][j] += v[i][j];

                if(x[i][j] < -5) x[i][j] = -5;
                else if(x[i][j] > 5) x[i][j] = 5;
            }

            double output = rosenbroke_function(x[i]);

            if(output<pbest_Score[i]){
                pbest_Score[i] = output;
                pbest[i] = x[i]; 
            } 
            if(output<global_best){
                global_best = output;
                globalbest_idx = i;
            } 
        }
    }

    cout<<global_best;
}