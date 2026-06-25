#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Student
{
public:
    int id;
    char name[50];
    int age;
    char course[50];
};

void addStudent()
{
    Student s;

    ofstream file("students.dat", ios::binary | ios::app);

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    cin.ignore();

    cout << "Enter Student Name: ";
    cin.getline(s.name, 50);

    cout << "Enter Age: ";
    cin >> s.age;

    cin.ignore();

    cout << "Enter Course: ";
    cin.getline(s.course, 50);

    file.write((char*)&s, sizeof(s));

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents()
{
    Student s;

    ifstream file("students.dat", ios::binary);

    cout << "\n----- Student Records -----\n";

    while (file.read((char*)&s, sizeof(s)))
    {
        cout << "\nID      : " << s.id;
        cout << "\nName    : " << s.name;
        cout << "\nAge     : " << s.age;
        cout << "\nCourse  : " << s.course;
        cout << "\n--------------------------\n";
    }

    file.close();
}

void updateStudent()
{
    int id;
    bool found = false;

    cout << "\nEnter Student ID to Update: ";
    cin >> id;

    fstream file("students.dat", ios::binary | ios::in | ios::out);

    Student s;

    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.id == id)
        {
            found = true;

            cout << "\nEnter New Name: ";
            cin.ignore();
            cin.getline(s.name, 50);

            cout << "Enter New Age: ";
            cin >> s.age;

            cin.ignore();

            cout << "Enter New Course: ";
            cin.getline(s.course, 50);

            file.seekp(-sizeof(s), ios::cur);

            file.write((char*)&s, sizeof(s));

            cout << "\nStudent Updated Successfully!\n";

            break;
        }
    }

    if (!found)
    {
        cout << "\nStudent Not Found!\n";
    }

    file.close();
}

void deleteStudent()
{
    int id;
    bool found = false;

    cout << "\nEnter Student ID to Delete: ";
    cin >> id;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    Student s;

    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.id == id)
        {
            found = true;
        }
        else
        {
            temp.write((char*)&s, sizeof(s));
        }
    }

    file.close();
    temp.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        cout << "\nStudent Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 5);

    return 0;
}