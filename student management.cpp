#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Student
{
    int roll;
    char name[50];
    float marks;

public:
    void getData()
    {
        cout << "Enter Roll Number: ";
        cin >> roll;

        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Marks: ";
        cin >> marks;
    }

    void showData()
    {
        cout << "\nRoll Number : " << roll;
        cout << "\nName        : " << name;
        cout << "\nMarks       : " << marks << endl;
    }

    int getRoll()
    {
        return roll;
    }
};

void addStudent()
{
    Student s;

    ofstream file("students.dat", ios::binary | ios::app);

    s.getData();

    file.write((char*)&s, sizeof(s));

    file.close();

    cout << "\nStudent Record Added Successfully!\n";
}

void displayStudents()
{
    Student s;

    ifstream file("students.dat", ios::binary);

    if (!file)
    {
        cout << "File not found!\n";
        return;
    }

    cout << "\n===== Student Records =====\n";

    while (file.read((char*)&s, sizeof(s)))
    {
        s.showData();
        cout << "------------------------\n";
    }

    file.close();
}

void searchStudent()
{
    Student s;
    int roll, found = 0;

    ifstream file("students.dat", ios::binary);

    cout << "Enter Roll Number to Search: ";
    cin >> roll;

    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.getRoll() == roll)
        {
            cout << "\nRecord Found!\n";
            s.showData();
            found = 1;
        }
    }

    file.close();

    if (!found)
        cout << "\nRecord Not Found!\n";
}

void deleteStudent()
{
    Student s;
    int roll, found = 0;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.getRoll() == roll)
        {
            found = 1;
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
        cout << "\nRecord Deleted Successfully!\n";
    else
        cout << "\nRecord Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addStudent();
            break;

        case 2:
            displayStudents();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            deleteStudent();
            break;

        case 5:
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}