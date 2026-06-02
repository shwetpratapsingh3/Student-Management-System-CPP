#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;

// Class defining the Student structure and operations
class Student {
private:
    int rollNumber;
    string name;
    string course;
    string phoneNumber;

public:
    // Constructor
    Student() : rollNumber(0), name(""), course(""), phoneNumber("") {}

    // Getters for File Handling Operations
    int getRollNumber() const { return rollNumber; }
    string getName() const { return name; }
    string getCourse() const { return course; }
    string getPhoneNumber() const { return phoneNumber; }

    // Setters
    void setRecord(int roll, string n, string c, string phone) {
        rollNumber = roll;
        name = n;
        course = c;
        phoneNumber = phone;
    }

    // Capture system input from console
    void inputStudentDetails() {
        cout << "\nEnter Roll Number: ";
        while (!(cin >> rollNumber)) {
            cout << "Invalid input. Enter a numeric Roll Number: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        cin.ignore(); // Clear newline buffer
        cout << "Enter Student Full Name: ";
        getline(cin, name);
        cout << "Enter Course/Branch: ";
        getline(cin, course);
        cout << "Enter Contact Phone Number: ";
        getline(cin, phoneNumber);
    }

    // Display formatted row format
    void displayRowFormat() const {
        cout << left << setw(12) << rollNumber 
             << setw(25) << name 
             << setw(20) << course 
             << setw(15) << phoneNumber << endl;
    }
};

// Global Configuration for File Name
const string FILE_NAME = "student_records.txt";

// Feature 1: Add a New Student Record to File
void addStudentRecord() {
    Student s;
    s.inputStudentDetails();

    // Check if Roll Number already exists to prevent duplication
    ifstream readfile(FILE_NAME);
    string line;
    int roll;
    if (readfile.is_open()) {
        while (getline(readfile, line)) {
            stringstream ss(line);
            string tempRoll;
            getline(ss, tempRoll, ',');
            if (!tempRoll.empty()) {
                roll = stoi(tempRoll);
                if (roll == s.getRollNumber()) {
                    cout << "\n[Error] Student with Roll Number " << roll << " already exists!\n";
                    readfile.close();
                    return;
                }
            }
        }
        readfile.close();
    }

    // Append raw data into the file using Comma-Separated Values (CSV format)
    ofstream file(FILE_NAME, ios::app);
    if (file.is_open()) {
        file << s.getRollNumber() << "," 
             << s.getName() << "," 
             << s.getCourse() << "," 
             << s.getPhoneNumber() << "\n";
        file.close();
        cout << "\n[Success] Student record saved persistently to disk.\n";
    } else {
        cout << "\n[Error] Unable to open storage file.\n";
    }
}

// Feature 2: Display All Records from File
void displayAllRecords() {
    ifstream file(FILE_NAME);
    string line;

    if (!file.is_open()) {
        cout << "\n[Info] No database file found. Add a record first!\n";
        return;
    }

    cout << "\n======================================================================\n";
    cout << "                      ALL REGISTERED STUDENT RECORDS                  \n";
    cout << "======================================================================\n";
    cout << left << setw(12) << "Roll No" 
         << setw(25) << "Name" 
         << setw(20) << "Course" 
         << setw(15) << "Phone Number" << endl;
    cout << "----------------------------------------------------------------------\n";

    bool recordsFound = false;
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string rStr, name, course, phone;
        
        getline(ss, rStr, ',');
        getline(ss, name, ',');
        getline(ss, course, ',');
        getline(ss, phone, ',');

        Student s;
        s.setRecord(stoi(rStr), name, course, phone);
        s.displayRowFormat();
        recordsFound = true;
    }

    if (!recordsFound) {
        cout << "                     No student records found.                        \n";
    }
    cout << "======================================================================\n";
    file.close();
}

// Feature 3: Update Student Details
void updateStudentRecord() {
    int targetRoll;
    cout << "\nEnter the Roll Number of the student to update: ";
    cin >> targetRoll;

    ifstream infile(FILE_NAME);
    ofstream outfile("temp.txt"); // Write valid records here
    
    if (!infile.is_open()) {
        cout << "\n[Error] No record file exists yet.\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(infile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string rStr, name, course, phone;
        
        getline(ss, rStr, ',');
        getline(ss, name, ',');
        getline(ss, course, ',');
        getline(ss, phone, ',');

        if (stoi(rStr) == targetRoll) {
            found = true;
            cout << "\n--- Current Record Details Found ---";
            cout << "\nName: " << name << " | Course: " << course << " | Phone: " << phone << "\n";
            
            // Collect new updated values
            cin.ignore();
            cout << "\nEnter New Name: ";
            getline(cin, name);
            cout << "Enter New Course: ";
            getline(cin, course);
            cout << "Enter New Phone Number: ";
            getline(cin, phone);
        }
        // Write back either old record or modified record to the temp file
        outfile << rStr << "," << name << "," << course << "," << phone << "\n";
    }

    infile.close();
    outfile.close();

    // Remove old base file and swap name from temporary file
    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());

    if (found) {
        cout << "\n[Success] Student record modified successfully.\n";
    } else {
        cout << "\n[Error] Student with Roll Number " << targetRoll << " not found.\n";
    }
}

// Feature 4: Delete Student Record
void deleteStudentRecord() {
    int targetRoll;
    cout << "\nEnter the Roll Number of the student to delete: ";
    cin >> targetRoll;

    ifstream infile(FILE_NAME);
    ofstream outfile("temp.txt");

    if (!infile.is_open()) {
        cout << "\n[Error] Database storage file does not exist.\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(infile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string rStr, name, course, phone;
        
        getline(ss, rStr, ',');
        getline(ss, name, ',');
        getline(ss, course, ',');
        getline(ss, phone, ',');

        if (stoi(rStr) == targetRoll) {
            found = true; // Skip writing this line to drop the record completely
            continue;
        }
        outfile << rStr << "," << name << "," << course << "," << phone << "\n";
    }

    infile.close();
    outfile.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());

    if (found) {
        cout << "\n[Success] Student record erased from persistent memory storage.\n";
    } else {
        cout << "\n[Error] Student with Roll Number " << targetRoll << " not found.\n";
    }
}

// Menu-Driven Execution Layer
int main() {
    int choice;
    
    while (true) {
        cout << "\n============================================\n";
        cout << "      STUDENT MANAGEMENT SYSTEM (C++)        \n";
        cout << "============================================\n";
        cout << "1. Add New Student Record\n";
        cout << "2. Display All Student Records\n";
        cout << "3. Update Student Record by Roll No\n";
        cout << "4. Delete Student Record by Roll No\n";
        cout << "5. Exit Application\n";
        cout << "--------------------------------------------\n";
        cout << "Enter your operational choice (1-5): ";
        
        if (!(cin >> choice)) {
            cout << "\n[Alert] Invalid Entry. Please input a valid integer option.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addStudentRecord();
                break;
            case 2:
                displayAllRecords();
                break;
            case 3:
                updateStudentRecord();
                break;
            case 4:
                deleteStudentRecord();
                break;
            case 5:
                cout << "\nThank you for utilizing the Student Management System. Exiting...\n";
                return 0;
            default:
                cout << "\n[Warning] Option out of range. Please choose between 1 and 5.\n";
        }
    }
    return 0;
}