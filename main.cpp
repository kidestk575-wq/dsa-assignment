#include <iostream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

struct Student {
    int id;
    string name;
    string department;
    int year;
    float gpa;
};

struct Node {
    Student data;
    Node* next;
    Node* prev;
};

class StudentManagement {
private:
    Node* head;
    Node* tail;

    bool isDuplicate(int id) {
        Node* temp = head;

        while (temp != nullptr) {
            if (temp->data.id == id)
                return true;

            temp = temp->next;
        }

        return false;
    }

    Node* findStudent(int id) {
        Node* temp = head;

        while (temp != nullptr) {
            if (temp->data.id == id)
                return temp;

            temp = temp->next;
        }

        return nullptr;
    }

    Student inputStudent() {
        Student s;

        cout << "Enter Student ID: ";
        cin >> s.id;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Full Name: ";
        getline(cin, s.name);

        cout << "Enter Department: ";
        getline(cin, s.department);

        cout << "Enter Year of Study: ";
        cin >> s.year;

        cout << "Enter GPA: ";
        cin >> s.gpa;

        return s;
    }

    void displayHeader() {
        cout << left
             << setw(10) << "ID"
             << setw(25) << "Name"
             << setw(20) << "Department"
             << setw(10) << "Year"
             << setw(10) << "GPA" << '\n';

        cout << string(75, '-') << '\n';
    }

    void displayStudent(const Student& s) {
        cout << left
             << setw(10) << s.id
             << setw(25) << s.name
             << setw(20) << s.department
             << setw(10) << s.year
             << fixed << setprecision(2)
             << s.gpa << '\n';
    }

public:
    StudentManagement() {
        head = nullptr;
        tail = nullptr;
    }

    ~StudentManagement() {
        Node* temp = head;

        while (temp != nullptr) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

    void addBeginning() {
        Student s = inputStudent();

        if (isDuplicate(s.id)) {
            cout << "Student ID already exists!\n";
            return;
        }

        Node* newNode = new Node;
        newNode->data = s;
        newNode->prev = nullptr;
        newNode->next = head;

        if (head != nullptr)
            head->prev = newNode;
        else
            tail = newNode;

        head = newNode;

        cout << "Student added successfully!\n";
    }

    void addEnd() {
        Student s = inputStudent();

        if (isDuplicate(s.id)) {
            cout << "Student ID already exists!\n";
            return;
        }

        Node* newNode = new Node;
        newNode->data = s;
        newNode->next = nullptr;
        newNode->prev = tail;

        if (tail != nullptr)
            tail->next = newNode;
        else
            head = newNode;

        tail = newNode;

        cout << "Student added successfully!\n";
    }

    void insertPosition() {
        int position;
        int count = 0;

        cout << "Enter position: ";
        cin >> position;

        Node* temp = head;

        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }

        if (position < 1 || position > count + 1) {
            cout << "Invalid position!\n";
            return;
        }

        if (position == 1) {
            addBeginning();
            return;
        }

        if (position == count + 1) {
            addEnd();
            return;
        }

        Student s = inputStudent();

        if (isDuplicate(s.id)) {
            cout << "Student ID already exists!\n";
            return;
        }

        temp = head;

        for (int i = 1; i < position; i++)
            temp = temp->next;

        Node* newNode = new Node;
        newNode->data = s;
        newNode->next = temp;
        newNode->prev = temp->prev;

        temp->prev->next = newNode;
        temp->prev = newNode;

        cout << "Student inserted successfully!\n";
    }

    void displayForward() {
        if (head == nullptr) {
            cout << "Student list is empty!\n";
            return;
        }

        cout << "\nSTUDENT RECORDS (FORWARD)\n";
        displayHeader();

        Node* temp = head;

        while (temp != nullptr) {
            displayStudent(temp->data);
            temp = temp->next;
        }
    }

    void displayBackward() {
        if (tail == nullptr) {
            cout << "Student list is empty!\n";
            return;
        }

        cout << "\nSTUDENT RECORDS (BACKWARD)\n";
        displayHeader();

        Node* temp = tail;

        while (temp != nullptr) {
            displayStudent(temp->data);
            temp = temp->prev;
        }
    }

    void searchStudent() {
        int id;

        cout << "Enter Student ID to search: ";
        cin >> id;

        Node* temp = findStudent(id);

        if (temp == nullptr) {
            cout << "Student not found!\n";
        } else {
            cout << "\nStudent found:\n";
            displayHeader();
            displayStudent(temp->data);
        }
    }

    void updateStudent() {
        int id;

        cout << "Enter Student ID to update: ";
        cin >> id;

        Node* temp = findStudent(id);

        if (temp == nullptr) {
            cout << "Student not found!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Full Name: ";
        getline(cin, temp->data.name);

        cout << "Enter New Department: ";
        getline(cin, temp->data.department);

        cout << "Enter New Year of Study: ";
        cin >> temp->data.year;

        cout << "Enter New GPA: ";
        cin >> temp->data.gpa;

        cout << "Student updated successfully!\n";
    }

    void deleteStudent() {
        int id;

        cout << "Enter Student ID to delete: ";
        cin >> id;

        Node* temp = findStudent(id);

        if (temp == nullptr) {
            cout << "Student not found!\n";
            return;
        }

        if (temp->prev != nullptr)
            temp->prev->next = temp->next;
        else
            head = temp->next;

        if (temp->next != nullptr)
            temp->next->prev = temp->prev;
        else
            tail = temp->prev;

        delete temp;

        cout << "Student deleted successfully!\n";
    }

    void countStudents() {
        int count = 0;
        Node* temp = head;

        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }

        cout << "Total number of students: " << count << '\n';
    }

    void menu() {
        int choice;

        do {
            cout << "\n====================================\n";
            cout << "       STUDENT MANAGEMENT SYSTEM\n";
            cout << "====================================\n";
            cout << "1. Add Student at Beginning\n";
            cout << "2. Add Student at End\n";
            cout << "3. Insert Student at Position\n";
            cout << "4. Display Students (Forward)\n";
            cout << "5. Display Students (Backward)\n";
            cout << "6. Search Student by ID\n";
            cout << "7. Update Student Information\n";
            cout << "8. Delete Student by ID\n";
            cout << "9. Count Total Students\n";
            cout << "0. Exit\n";
            cout << "====================================\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                cout << "Invalid input! Enter a number.\n";

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                continue;
            }

            switch (choice) {
                case 1:
                    addBeginning();
                    break;

                case 2:
                    addEnd();
                    break;

                case 3:
                    insertPosition();
                    break;

                case 4:
                    displayForward();
                    break;

                case 5:
                    displayBackward();
                    break;

                case 6:
                    searchStudent();
                    break;

                case 7:
                    updateStudent();
                    break;

                case 8:
                    deleteStudent();
                    break;

                case 9:
                    countStudents();
                    break;

                case 0:
                    cout << "Thank you for using the system!\n";
                    break;

                default:
                    cout << "Invalid choice! Try again.\n";
            }

        } while (choice != 0);
    }
};

int main() {
    StudentManagement system;

    system.menu();

    return 0;
}
