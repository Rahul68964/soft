#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Display a fuzzy relation matrix
void displayMatrix(const vector<vector<double>>& mat) {
    for (const auto& row : mat) {
        for (double val : row)
            cout << val << "\t";
        cout << endl;
    }
}

// Fuzzy Union
vector<vector<double>> fuzzyUnion(const vector<vector<double>>& R1, const vector<vector<double>>& R2) {
    int m = R1.size(), n = R1[0].size();
    vector<vector<double>> result(m, vector<double>(n));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            result[i][j] = max(R1[i][j], R2[i][j]);
    return result;
}

// Fuzzy Intersection
vector<vector<double>> fuzzyIntersection(const vector<vector<double>>& R1, const vector<vector<double>>& R2) {
    int m = R1.size(), n = R1[0].size();
    vector<vector<double>> result(m, vector<double>(n));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            result[i][j] = min(R1[i][j], R2[i][j]);
    return result;
}

int main() {
    // Example fuzzy relations
    vector<vector<double>> R1 = {
        {0.2, 0.5, 0.7},
        {0.8, 0.3, 0.6}
    };

    vector<vector<double>> R2 = {
        {0.6, 0.4, 0.5},
        {0.7, 0.9, 0.2}
    };

    cout << "Relation R1:\n"; displayMatrix(R1);
    cout << "\nRelation R2:\n"; displayMatrix(R2);

    // --- Union ---
    auto R_union = fuzzyUnion(R1, R2);
    cout << "\nFuzzy Union (R1 ∪ R2):\n";
    displayMatrix(R_union);

    // --- Intersection ---
    auto R_intersection = fuzzyIntersection(R1, R2);
    cout << "\nFuzzy Intersection (R1 ∩ R2):\n";
    displayMatrix(R_intersection);

    return 0;
}
