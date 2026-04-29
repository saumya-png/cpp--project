#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

class Student
{
public:
    int rollNo;
    string name;
    float marks;

    void input()
    {
        cout << "Enter Roll Number: ";
        cin >> rollNo;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Marks: ";
        cin >> marks;
    }

    string getGrade()
    {
        if (marks >= 90) return "A+";
        else if (marks >= 80) return "A";
        else if (marks >= 70) return "B";
        else if (marks >= 60) return "C";
        else if (marks >= 40) return "D";
        else return "F";
    }

    string getStatus()
    {
        if (marks >= 40)
            return "Pass";
        else
            return "Fail";
    }

    void display()
    {
        cout << rollNo << "\t"
             << name << "\t"
             << marks << "\t"
             << getGrade() << "\t"
             << getStatus() << endl;
    }
};

vector<Student> students;

void saveToFile()
{
    ofstream file("students.txt");

    for (auto s : students)
    {
        file << s.rollNo << endl;
        file << s.name << endl;
        file << s.marks << endl;
    }

    file.close();
}

void loadFromFile()
{
    ifstream file("students.txt");
    Student s;

    while (file >> s.rollNo)
    {
        file.ignore();
        getline(file, s.name);
        file >> s.marks;
        file.ignore();
        students.push_back(s);
    }

    file.close();
}

void addStudent()
{
    Student s;
    s.input();
    students.push_back(s);
    saveToFile();

    cout << "\nStudent added successfully.\n";
}

void displayStudents()
{
    if (students.empty())
    {
        cout << "\nNo records found.\n";
        return;
    }

    cout << "\nRoll\tName\tMarks\tGrade\tStatus\n";
    cout << "--------------------------------------------\n";

    for (auto s : students)
        s.display();
}

void searchStudent()
{
    int roll;
    cout << "Enter Roll Number to search: ";
    cin >> roll;

    for (auto s : students)
    {
        if (s.rollNo == roll)
        {
            cout << "\nStudent Found:\n";
            cout << "Roll\tName\tMarks\tGrade\tStatus\n";
            s.display();
            return;
        }
    }

    cout << "\nStudent not found.\n";
}

void updateStudent()
{
    int roll;
    cout << "Enter Roll Number to update: ";
    cin >> roll;

    for (auto &s : students)
    {
        if (s.rollNo == roll)
        {
            cout << "Enter new marks: ";
            cin >> s.marks;
            saveToFile();
            cout << "\nRecord updated successfully.\n";
            return;
        }
    }

    cout << "\nStudent not found.\n";
}

void deleteStudent()
{
    int roll;
    cout << "Enter Roll Number to delete: ";
    cin >> roll;

    for (int i = 0; i < students.size(); i++)
    {
        if (students[i].rollNo == roll)
        {
            students.erase(students.begin() + i);
            saveToFile();
            cout << "\nRecord deleted successfully.\n";
            return;
        }
    }

    cout << "\nStudent not found.\n";
}

void highestMarks()
{
    if (students.empty()) return;

    Student top = students[0];

    for (auto s : students)
        if (s.marks > top.marks)
            top = s;

    cout << "\nTopper:\n";
    cout << "Roll\tName\tMarks\tGrade\tStatus\n";
    top.display();
}

void lowestMarks()
{
    if (students.empty()) return;

    Student low = students[0];

    for (auto s : students)
        if (s.marks < low.marks)
            low = s;

    cout << "\nLowest Marks:\n";
    cout << "Roll\tName\tMarks\tGrade\tStatus\n";
    low.display();
}

void averageMarks()
{
    if (students.empty()) return;

    float sum = 0;

    for (auto s : students)
        sum += s.marks;

    cout << "\nAverage Marks = " << sum / students.size() << endl;
}

void sortRecords()
{
    sort(students.begin(), students.end(), [](Student a, Student b)
    {
        return a.marks > b.marks;
    });

    cout << "\nRecords sorted successfully.\n";
    displayStudents();
}

int main()
{
    loadFromFile();

    int choice;

    do
    {
        cout << "\n===== PERSONAL DATA ANALYZER =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Highest Marks\n";
        cout << "7. Lowest Marks\n";
        cout << "8. Average Marks\n";
        cout << "9. Sort Records\n";
        cout << "10. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: highestMarks(); break;
            case 7: lowestMarks(); break;
            case 8: averageMarks(); break;
            case 9: sortRecords(); break;
            case 10: cout << "\nExiting...\n"; break;
            default: cout << "\nInvalid choice.\n";
        }

    } while(choice != 10);

    return 0;
}
