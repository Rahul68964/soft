#include <iostream>
#include <map>
#include <algorithm>
using namespace std;

class FuzzySet {
private:
    map<int, float> elements; 

public:
  
    void addElement(int element, float membership) {
        if (membership >= 0 && membership <= 1) {
            elements[element] = membership;
        } else {
            cout << "Membership value must be between 0 and 1.\n";
        }
    }

    void display() const {
        cout << "{ ";
        for (auto& e : elements) {
            cout << "(" << e.first << ", " << e.second << ") ";
        }
        cout << "}\n";
    }


    static FuzzySet unionSet(const FuzzySet& a, const FuzzySet& b) {
        FuzzySet result;
        for (auto& e : a.elements) {
            float maxVal = e.second;
            if (b.elements.count(e.first)) {
                maxVal = max(maxVal, b.elements.at(e.first));
            }
            result.addElement(e.first, maxVal);
        }
        for (auto& e : b.elements) {
            if (!a.elements.count(e.first)) {
                result.addElement(e.first, e.second);
            }
        }
        return result;
    }

    
    static FuzzySet intersectionSet(const FuzzySet& a, const FuzzySet& b) {
        FuzzySet result;
        for (auto& e : a.elements) {
            if (b.elements.count(e.first)) {
                float minVal = min(e.second, b.elements.at(e.first));
                result.addElement(e.first, minVal);
            }
        }
        return result;
    }


    FuzzySet complementSet() const {
        FuzzySet result;
        for (auto& e : elements) {
            result.addElement(e.first, 1.0f - e.second);
        }   
        return result;
    }
};

int main() {
    FuzzySet A, B;


    A.addElement(10, 1.0);
    A.addElement(20, 0.8);
    A.addElement(30, 0.5);

    B.addElement(20, 0.6);
    B.addElement(30, 0.7);
    B.addElement(40, 0.9);

    cout << "Set A: ";
    A.display();

    cout << "Set B: ";
    B.display();

    FuzzySet unionAB = FuzzySet::unionSet(A, B);
    cout << "Union (A U B): ";
    unionAB.display();

    FuzzySet intersectionAB = FuzzySet::intersectionSet(A, B);
    cout << "Intersection (A ^ B): ";
    intersectionAB.display();

    FuzzySet complementA = A.complementSet();
    cout << "Complement of A: ";
    complementA.display();

    return 0;
}
