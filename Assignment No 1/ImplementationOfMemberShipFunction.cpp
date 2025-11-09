#include <iostream>
#include <map>
#include <algorithm>
using namespace std;

class FuzzySet {
private:
    map<int, float> elements; 

public:
  
    void addElement(int element) {
        float membership = 1.0f - (static_cast<float>(element) / 100.0f);

        elements[element] = membership;
    }

    void display() const {
        cout << "{ ";
        for (auto& e : elements) {
            cout << "(" << e.first << ", " << e.second << ") ";
        }
        cout << "}\n";
    }


    
};

int main() {
    FuzzySet A, B;


    A.addElement(10);
    A.addElement(20);
    A.addElement(30);

    B.addElement(20);
    B.addElement(30);
    B.addElement(40);

    cout << "Set A: ";
    A.display();

    // cout << "Set B: ";
    B.display();

    
    return 0;
}
