#include<iostream>
#include<vector>
using namespace std;

void multiPoint(vector<int>&a, vector<int>&b, vector<int>&c){
    int n = a.size();
    bool change = false;
    int idx = 0;
    for(int i:c){
        if(change){
            for(int j=idx; j<i; j++){
                swap(a[j],b[j]);
            }
        }
        change = !change;
        idx = i;
    }

    if(change){
        for(int j=idx; j<a.size(); j++);
    }

}

int main(){
    vector<int> a = {1,2,3,4,5,6};
    vector<int> b = {7,8,9,10,11,12}; 
    vector<int> c = {2,4,6}; 
    multiPoint(a,b,c);

    cout<<"updated a : "<<endl;
    for(int i=0; i<a.size(); i++){
        cout<<a[i]<<" ";
    }

    cout<<endl<<"updated b : "<<endl;
    for(int i=0; i<b.size(); i++){
        cout<<b[i]<<" ";
    }
}