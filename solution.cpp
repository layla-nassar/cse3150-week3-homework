#include <iostream>
#include <cstring>   // strcpy, strlen
#include <stdexcept> // exceptions
using namespace std;

// Function declarations
void addStudent(char* name, double gpa, char* names[], double gpas[], int& size, int capacity);
void updateGPA(double* gpaPtr, double newGpa);
void printStudent(const char* name, const double& gpa);
double averageGPA(const double gpas[], int size);

// Function definitions
void addStudent(char* name, double gpa, char* names[], double gpas[], int& size, int capacity) {
    if (size >= capacity) {
        throw "List full";  // error if array is full
    }
    names[size] = new char[strlen(name) + 1]; // allocate memory for name
    strcpy(names[size], name);                // copy into array
    gpas[size] = gpa;                         // store GPA
    size++;
}

void updateGPA(double* gpaPtr, double newGpa) {
    if (gpaPtr != nullptr) {
        *gpaPtr = newGpa;
    }
}

void printStudent(const char* name, const double& gpa) {
    cout << name << " - " << gpa << endl;
}

double averageGPA(const double gpas[], int size) {
    if (size == 0) {
        throw "No students";  // error if empty list
    }
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += gpas[i];
    }
    return sum / size;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: ./program <capacity>" << endl;
        return 1;
    }

    int capacity = stoi(argv[1]);
    char* names[capacity];
    double gpas[capacity];
    int size = 0;

    int choice;
    do {
        cout << "Menu:\n";
        cout << "1. Add Student\n";
        cout << "2. Update GPA\n";
        cout << "3. Print Students\n";
        cout << "4. Average GPA\n";
        cout << "5. Quit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            char temp[100];
            double gpa;
            cout << "Enter name: ";
            cin >> temp;
            cout << "Enter GPA: ";
            cin >> gpa;
            try {
                addStudent(temp, gpa, names, gpas, size, capacity);
            } catch (const char* msg) {
                cout << msg << endl;
            }
        } else if (choice == 2) {
            int idx;
            double newGpa;
            cout << "Enter index: ";
            cin >> idx;
            cout << "Enter new GPA: ";
            cin >> newGpa;
            if (idx >= 0 && idx < size) {
                updateGPA(&gpas[idx], newGpa);
            }
        } else if (choice == 3) {
            for (int i = 0; i < size; i++) {
                printStudent(names[i], gpas[i]);
            }
        } else if (choice == 4) {
            try {
                double avg = averageGPA(gpas, size);
                cout << "Average GPA: " << static_cast<int>(avg) << endl;
            } catch (const char* msg) {
                cout << msg << endl;
            }
        }
    } while (choice != 5);

    return 0;
}
