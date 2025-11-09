#include <iostream>
#include <vector>
using namespace std;

// Two-point crossover function
void twoPointCrossover(vector<int>& a, vector<int>& b, int idx1, int idx2) {
    int n = a.size();

    // Ensure idx1 < idx2
    if (idx1 > idx2) swap(idx1, idx2);

    // Swap the elements between idx1 and idx2
    for (int i = idx1; i <= idx2 && i < n; i++) {
        swap(a[i], b[i]);
    }
}

int main() {
    vector<int> a = {1, 2, 3, 4, 5, 6};
    vector<int> b = {7, 8, 9, 10, 11, 12};

    int point1 = 2;
    int point2 = 4;

    twoPointCrossover(a, b, point1, point2);

    cout << "Updated a: ";
    for (int i = 0; i < a.size(); i++) {
        cout << a[i] << " ";
    }

    cout << "\nUpdated b: ";
    for (int i = 0; i < b.size(); i++) {
        cout << b[i] << " ";
    }

    return 0;
}
