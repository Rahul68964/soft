#include<iostream>
#include<vector>
#include<map>
#include<algorithm>
#include <cstdlib>
#include <ctime> 
using namespace std;

vector<float> calculateFitness(vector<int> initialState){
    vector<float> ans;
    int sum=0;

    for(int i=0; i<initialState.size(); i++){
        sum += initialState[i];
    };
    cout<<"sum : "<<sum<<endl;
    for(int i=0; i<initialState.size(); i++){
        ans.push_back( static_cast<float>(initialState[i]) / static_cast<float>(sum));
    }

    return ans;
}

vector<float> probabilityVector(vector<float>fitness){
   vector<float> ans;
   float sum = 0;
    for(int i=0; i<fitness.size(); i++){
       sum += fitness[i];
       ans.push_back(sum);
    }
    return ans;

}

vector<int> rotateWheel(vector<float>probabilityVector, vector<int> initialState, int n){
    vector<int>ans;

    for(int i=0; i<n; i++){
        double random_value = static_cast<double>(rand()) / (static_cast<double>(RAND_MAX) + 1.0);
        int j=0;
        while(probabilityVector[j]<random_value && j<probabilityVector.size()){
            j++;
        }
        ans.push_back(initialState[j]);
    }
    return ans;
}

int main(){
    srand(time(NULL));
    vector<int> initialState={34,43,22,15,23,45,78,93};
    vector<float> fitness = calculateFitness(initialState);
    vector<float> probabilityvector = probabilityVector(fitness);
    vector<int> ans = rotateWheel(probabilityvector, initialState, 5);

    for(int i=0; i<ans.size(); i++){
        cout<<ans[i]<<" Selected"<<endl;
    }

    
}