#include <iostream>
#include <cstring>   // for strlen, strcpy

// TODO: function prototypes
using std::cout, std::cin, std::endl;

// TODO: implement addStudent
void addStudent(char* name, double gpa, char* names[], double gpas[], int& size, int capacity) {
    if (size >= capacity) {
        throw "List full";
    } else {
        names[size] = name;
        gpas[size] = gpa;
        size += 1;
    }
}

// TODO: implement updateGPA
void updateGPA(double* gpaPtr, double newGPA) {
    *gpaPtr = newGPA;
}

// TODO: implement printStudent
void printStudent(const char* name, const double& gpa) {
    cout << "Name: " << name << "GPA: " << gpa << endl;
}

// TODO: implement averageGPA
double averageGPA(const double gpas[], int size) {
    double sum = 0;
    if (size < 1) {
        throw "No students";
    } else {
        for (int i=0; i<size; i++) {
        sum += gpas[i];
        }
    }
    return sum/size;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./program <capacity>" << std::endl;
        return 1;
    }

    int capacity = std::stoi(argv[1]);
    char* names[capacity];
    double gpas[capacity];
    int size = 0;

    int choice;
    do {
        std::cout << "Menu:\n";
        std::cout << "1. Add student\n";
        std::cout << "2. Update GPA\n";
        std::cout << "3. Print all students\n";
        std::cout << "4. Compute average GPA\n";
        std::cout << "5. Quit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                // TODO: implement menu logic
                char tempName[100];
                double tempGPA;
                cout << "Enter student name: ";
                cin.ignore();
                cin.getline(tempName, 100);
                cout << "Enter student GPA: ";
                cin >> tempGPA;

                char* newName = new char[strlen(tempName) + 1];
                strcpy(newName, tempName);

                try {
                    addStudent(newName, tempGPA, names, gpas, size, capacity);
                } catch (const char* msg) {
                    cout << msg << endl;
                }
                break;
            }
            case 2: {
                // TODO: implement menu logic
                int index;
                cout << "Enter index of student: ";
                cin >> index;

                double newgpa;
                cout << "Enter New GPA: ";
                cin >> newgpa;

                if (index < 0 || index >= size) {
                    cout << "Not within range" << endl;
                } else {
                    updateGPA(&gpas[index], newgpa);
                }
                break;
            }
            case 3: {
                // TODO: implement menu logic
                if (size == 0) {
                    cout << "No students" << endl;
                } else {
                    for (int i = 0; i < size; i++) {
                        printStudent(names[i], gpas[i]);
                    }
                }
                break;
            }
            case 4: {
                // TODO: implement menu logic
                try {
                    double avg = averageGPA(gpas, size);
                    cout << "Average GPA: " << avg 
                         << " (rounded = " << static_cast<int>(avg) << ")" << endl;
                } catch (const char* msg) {
                    cout << msg << endl;
                }
                break;
            }
            case 5: {
                std::cout << "Goodbye!" << std::endl;
                break;
            }
            default: {
                std::cout << "Invalid choice" << std::endl;
            }
        }
    } while (choice != 5);

    // TODO: free memory
    for (int i = 0; i < size; i++) {
        delete[] names[i];
    }

    return 0;
}
