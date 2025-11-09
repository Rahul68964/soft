#include<iostream>
#include<vector>
using namespace std;

void singlePoint(vector<int>&a, vector<int>&b, int idx){
    int n = a.size();
    for(int i=idx; i<n; i++){
        swap(a[i], b[i]);
    }

}

int main(){
    vector<int> a = {1,2,3,4,5,6};
    vector<int> b = {7,8,9,10,11,12};
    singlePoint(a,b,3);

    cout<<"updated a : "<<endl;
    for(int i=0; i<a.size(); i++){
        cout<<a[i]<<" ";
    }

    cout<<endl<<"updated b : "<<endl;
    for(int i=0; i<b.size(); i++){
        cout<<b[i]<<" ";
    }
}