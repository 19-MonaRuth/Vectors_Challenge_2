#include <iostream>
#include <vector>
#include <string>
#include <limits>      // For input validation
#include <numeric>     // For std::accumulate
#include <algorithm>   // For std::min_element, std::max_element

// Function to get a valid number input from user
double getValidDouble() {
    double value;
    while (true) {
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear(); // Clear error
            std::cin.ignore(1000, '\n'); // Discard bad input
            std::cout << "Invalid input. Please enter a number: ";
        } else {
            std::cin.ignore(1000, '\n'); // Clear buffer
            return value;
        }
    }
}

// Add a grade to the vector array 
void addGrade(std::vector<double>& grades) {
    std::cout << "Enter a grade: ";
    double grade = getValidDouble();
    grades.push_back(grade); // pushing it into our vector array 
    std::cout << "Grade added\n"; // tell user that we added the grade / confirmation
}

// Display all grades or if none display a message
void displayGrades(const std::vector<double>& grades) {
    // If there are no grades in array 
    if (grades.empty()) {
        std::cout << "No grades in our gradebook.\n";
        return;
    }
    // Grades in array. then we display
    std::cout << "Grades:\n";
    for (size_t i = 0; i < grades.size(); ++i) {
        std::cout << "Grade " << i + 1 << ": " << grades[i] << "\n";
    }
}

// Function to calculate and display average
void calculateAverage(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "No grades to calculate average.\n";
        return;
    }
    double sum = std::accumulate(grades.begin(), grades.end(), 0.0);
    double average = sum / grades.size();
    std::cout << "The Average grade: " << average << "\n";
}

// Find and display highest and lowest grades
void findMinMax(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "No grades to analyze.\n";
        return;
    }

    // Functions are imported from <algorithm>
    // Checks the minimum and  maximumn grade from when gradebook begins to the gradebook's last grade 
    double minGrade = *std::min_element(grades.begin(), grades.end());
    double maxGrade = *std::max_element(grades.begin(), grades.end());
    std::cout << "Lowest grade: " << minGrade << "\n";
    std::cout << "Highest grade: " << maxGrade << "\n";
}

// Count grades above a threshold, basically finding our grades that are above our users input
void countAboveThreshold(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "No grades to analyze.\n";
        return;
    }
    std::cout << "Enter threshold: ";
    double threshold = getValidDouble();
    int count = 0;
    for (double grade : grades) {
        if (grade > threshold) {
            count++;
        }
    }
    std::cout << count << " grade(s) above " << threshold << ".\n";
}

int main() {
    std::vector<double> grades; //Initializing our vector array 
    int choice; // Initializing our user's input

    do { // same as while function but safer since it checks the condition afterwards
        std::cout << "\n=== Grade Analyzer Menu ===\n";
        std::cout << "1. Add a Grade\n";
        std::cout << "2. Display All Grades\n";
        std::cout << "3. Calculate Average Grade\n";
        std::cout << "4. Find Highest and Lowest Grade\n";
        std::cout << "5. Count Grades Above Threshold\n";
        std::cout << "6. Quit\n";
        std::cout << "Enter your choice: ";
        
        // Calling our specific choice function
        choice = static_cast<int>(getValidDouble());

        switch (choice) {
            case 1: addGrade(grades); break; // break basically says to the current function to stope
            case 2: displayGrades(grades); break;
            case 3: calculateAverage(grades); break;
            case 4: findMinMax(grades); break;
            case 5: countAboveThreshold(grades); break;
            case 6: std::cout << "Goodbye!\n"; break;
            default: std::cout << "Please choose a number between 1 and 6.\n";
        }

    } while (choice != 6);

    return 0;
}