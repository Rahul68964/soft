#include<iostream>
#include<vector>
#include<map>
#include<algorithm>
using namespace std;

vector<float> calculateFitness(vector<int> initialState){
    vector<float> ans;
    int sum=0;

    for(int i=0; i<initialState.size(); i++){
        sum += initialState[i];
    };
    cout<<"sum : "<<sum<<endl;
    float average = static_cast<float>(sum) / static_cast<float>(initialState.size());
    cout<<average<<endl;
    for(int i=0; i<initialState.size(); i++){
        ans.push_back( static_cast<float>(initialState[i]) / average);
    }

    return ans;
}

vector<int> selectedPoints(vector<float>fitness, vector<int> initialState, int p){
    map<float, int> mapp;
    for(int i=0; i<fitness.size(); i++){
        mapp[fitness[i]] = initialState[i];
    }

    for(auto i:mapp){
        cout<<i.first<<"->"<<i.second<<endl;
    }

    sort(fitness.begin(), fitness.end(), [](int a, int b){ return b<a;});
    vector<int> ans;
    for(int i=0; i<p; i++){
        ans.push_back(mapp[fitness[i]]);
    }
    return ans;

}

int main(){
    vector<int> initialState={34,43,22,15,23,45,78,93};
    vector<float> fitness = calculateFitness(initialState);
    vector<int> ans = selectedPoints(fitness, initialState, 3);

    for(int i=0; i<ans.size(); i++){
        cout<<ans[i]<<" ";
    }

    
}