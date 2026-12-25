#include <iostream>
#include <iomanip>  // Decimal formatting (setprecision) ke liye
#include <string>
using namespace std;

// Function: Marks ke hisaab se Grade Point return karega (Standard 10-point scale)
int getGradePoint(int marks) {
    if (marks >= 90) return 10;      // O (Outstanding)
    else if (marks >= 80) return 9;  // A+
    else if (marks >= 70) return 8;  // A
    else if (marks >= 60) return 7;  // B+
    else if (marks >= 50) return 6;  // B
    else if (marks >= 40) return 5;  // C (Pass)
    else return 0;                   // F (Fail)
}

// Function: Grade Point ke hisaab se Letter Grade return karega
string getLetterGrade(int gp) {
    if (gp == 10) return "O";
    else if (gp == 9) return "A+";
    else if (gp == 8) return "A";
    else if (gp == 7) return "B+";
    else if (gp == 6) return "B";
    else if (gp == 5) return "C";
    else return "F";
}

int main() {
    string studentName;
    int numSubjects;

    cout << "========================================\n";
    cout << "     B.Tech Semester SGPA Calculator    \n";
    cout << "========================================\n\n";

    cout << "Enter Student Name: ";
    getline(cin, studentName);

    cout << "Enter Number of Subjects: ";
    cin >> numSubjects;

    // Input validation
    if (numSubjects <= 0) {
        cout << "Invalid number of subjects!\n";
        return 1;
    }

    int totalCredits = 0;
    int totalWeightedPoints = 0;
    int totalMarks = 0;

    // Har subject ka data store karne ke liye simple arrays
    string subNames[20];
    int credits[20], marks[20], gradePoints[20];

    cout << "\n--- Enter Subject Details ---\n";
    for (int i = 0; i < numSubjects; i++) {
        cout << "\nSubject " << (i + 1) << " Name (single word, e.g. CPP, Maths): ";
        cin >> subNames[i];

        cout << "Credits for " << subNames[i] << ": ";
        cin >> credits[i];

        cout << "Marks (out of 100) for " << subNames[i] << ": ";
        cin >> marks[i];

        // Validation: marks 0 se 100 ke beech hone chahiye
        if (marks[i] < 0 || marks[i] > 100) {
            cout << "Invalid marks! Please enter between 0 and 100.\n";
            i--; // Same subject dobara puchhne ke liye
            continue;
        }

        gradePoints[i] = getGradePoint(marks[i]);
        totalCredits += credits[i];
        totalWeightedPoints += (credits[i] * gradePoints[i]);
        totalMarks += marks[i];
    }

    // Final SGPA & Percentage calculation
    double sgpa = (double)totalWeightedPoints / totalCredits;
    double percentage = (double)totalMarks / numSubjects;

    // Formatted Result Card Print karna
    cout << "\n\n========================================\n";
    cout << "          SEMESTER RESULT CARD          \n";
    cout << "========================================\n";
    cout << "Student : " << studentName << "\n";
    cout << "----------------------------------------\n";
    cout << left << setw(15) << "Subject" 
         << setw(10) << "Marks" 
         << setw(10) << "Credits" 
         << "Grade\n";
    cout << "----------------------------------------\n";

    for (int i = 0; i < numSubjects; i++) {
        cout << left << setw(15) << subNames[i]
             << setw(10) << marks[i]
             << setw(10) << credits[i]
             << getLetterGrade(gradePoints[i]) << "\n";
    }

    cout << "----------------------------------------\n";
    cout << fixed << setprecision(2);
    cout << "Total Percentage : " << percentage << "%\n";
    cout << "Final SGPA       : " << sgpa << " / 10.00\n";
    cout << "========================================\n";

    return 0;
}