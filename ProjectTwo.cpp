#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

// =====================
// Course structure
// =====================
struct Course {
    string number;                 // Course ID
    string title;                  // Course title
    vector<string> prerequisites;  // List of prerequisites
};

// Global vector to store courses
vector<Course> courses;

// Track if data is loaded
bool dataLoaded = false;

// =====================
// Convert string to uppercase (for user input matching)
// =====================
string toUpperCase(string str) {
    for (char& c : str) {
        c = toupper(c);
    }
    return str;
}

// =====================
// Load courses from file
// =====================
void loadCourses(string filename) {

    courses.clear();  // Clear old data

    ifstream file(filename);

    // Check if file opens
    if (!file.is_open()) {
        cout << "Error opening file" << endl;
        return;
    }

    string line;

    // Read each line
    while (getline(file, line)) {

        stringstream ss(line);
        Course course;

        // Parse course number and title
        getline(ss, course.number, ',');
        getline(ss, course.title, ',');

        string prereq;

        // Parse prerequisites
        while (getline(ss, prereq, ',')) {
            course.prerequisites.push_back(prereq);
        }

        // Add course to vector
        courses.push_back(course);
    }

    file.close();

    dataLoaded = true;
    cout << "Data loaded successfully." << endl;
}

// =====================
// Sort courses by number
// =====================
bool compareCourses(Course a, Course b) {
    return a.number < b.number;
}

// =====================
// Print all courses sorted
// =====================
void printCourseList() {

    if (!dataLoaded) {
        cout << "Please load data first." << endl;
        return;
    }

    // Sort alphabetically
    sort(courses.begin(), courses.end(), compareCourses);

    cout << "Here is a sample schedule:" << endl;

    // Print each course
    for (Course c : courses) {
        cout << c.number << ", " << c.title << endl;
    }
}

// =====================
// Print specific course
// =====================
void printCourse(string courseNumber) {

    if (!dataLoaded) {
        cout << "Please load data first." << endl;
        return;
    }

    courseNumber = toUpperCase(courseNumber);

    // Search for the course
    for (Course c : courses) {

        if (toUpperCase(c.number) == courseNumber) {

            cout << c.number << ", " << c.title << endl;

            cout << "Prerequisites: ";

            if (c.prerequisites.empty()) {
                cout << "None" << endl;
            }
            else {
                for (int i = 0; i < c.prerequisites.size(); i++) {
                    cout << c.prerequisites[i];

                    if (i != c.prerequisites.size() - 1) {
                        cout << ", ";
                    }
                }
                cout << endl;
            }

            return;
        }
    }

    cout << "Course not found" << endl;
}

// =====================
// Main menu
// =====================
int main() {

    int choice = 0;
    string filename;

    cout << "Welcome to the course planner." << endl;

    // Menu loop
    while (choice != 9) {

        cout << endl;
        cout << "1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;

        cout << "What would you like to do? ";

        // Handle invalid (non-number) input
        if (!(cin >> choice)) {
            cin.clear();                // clear error flag
            cin.ignore(1000, '\n');    // discard bad input
            cout << "Invalid input." << endl;
            continue;                  // go back to menu
        }

        // Option 1: Load file
        if (choice == 1) {
            cout << "Enter file name: ";
            cin >> filename;
            loadCourses(filename);
        }

        // Option 2: Print course list
        else if (choice == 2) {
            printCourseList();
        }

        // Option 3: Print specific course
        else if (choice == 3) {
            string courseNumber;
            cout << "What course do you want to know about? ";
            cin >> courseNumber;
            printCourse(courseNumber);
        }

        // Option 9: Exit
        else if (choice == 9) {
            cout << "Thank you for using the course planner!" << endl;
        }

        // Invalid input
        else {
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}