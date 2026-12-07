#include <iostream>
#include <string>
using namespace std;

struct Student {
    int roll;
    string name, cls;
    char att[30];       // Array: P or A for each day
    int days;           // days marked
    Student *next;      // Linked list pointer
};

Student *head = NULL;

// Search a student by roll number
Student *find(int roll) {
    for (Student *t = head; t != NULL; t = t->next)
        if (t->roll == roll) return t;
    return NULL;
}

// Present days count
int present(Student *s) {
    int p = 0;
    for (int i = 0; i < s->days; i++)
        if (s->att[i] == 'P') p++;
    return p;
}

void addStudent() {
    Student *s = new Student;
    cout << "Enter Roll Number: ";
    cin >> s->roll;
    cout << "Enter Name: ";
    cin >> s->name;
    cout << "Enter Class: ";
    cin >> s->cls;
    s->days = 0;
    s->next = head;     // add at start of list
    head = s;
    cout << "Student added.\n";
}

void markAttendance() {
    int roll;
    char c;
    cout << "Enter Roll Number: ";
    cin >> roll;
    Student *s = find(roll);
    if (s == NULL || s->days == 30) {
        cout << "Student not found or attendance full.\n";
        return;
    }
    cout << "Enter P (Present) or A (Absent): ";
    cin >> c;
    s->att[s->days] = c;
    s->days++;
    cout << "Attendance marked.\n";
}

void display() {
    cout << "\nRoll\tName\tClass\n";
    for (Student *t = head; t != NULL; t = t->next)
        cout << t->roll << "\t" << t->name << "\t" << t->cls << endl;
}

void search() {
    int roll;
    cout << "Enter Roll Number: ";
    cin >> roll;
    Student *s = find(roll);
    if (s == NULL)
        cout << "Student not found.\n";
    else
        cout << "Found: " << s->roll << " " << s->name << " " << s->cls << endl;
}

// Sort by roll number (bubble sort on linked list)
void sortList() {
    for (Student *a = head; a != NULL; a = a->next)
        for (Student *b = a->next; b != NULL; b = b->next)
            if (a->roll > b->roll) {
                Student *n1 = a->next, *n2 = b->next;
                Student temp = *a;      // swap data
                *a = *b;
                *b = temp;
                a->next = n1;           // fix links
                b->next = n2;
            }
    cout << "Sorted by Roll Number.\n";
}

void report() {
    cout << "\nRoll\tName\tDays\tPresent\tPercentage\n";
    for (Student *t = head; t != NULL; t = t->next) {
        float per = 0;
        if (t->days > 0) per = present(t) * 100.0 / t->days;
        cout << t->roll << "\t" << t->name << "\t" << t->days << "\t"
             << present(t) << "\t" << per << "%\n";
    }
}

int main() {
    int choice;
    do {
        cout << "\n===== COLLEGE ATTENDANCE SYSTEM =====\n\n";
        cout << "1. Add Student\n";
        cout << "2. Mark Attendance\n";
        cout << "3. Display Students\n";
        cout << "4. Search Student\n";
        cout << "5. Sort Students by Roll Number\n";
        cout << "6. Attendance Report\n";
        cout << "7. Exit\n\n";
        cout << "Enter your choice: ";
        cin >> choice;
        if (choice == 1) addStudent();
        else if (choice == 2) markAttendance();
        else if (choice == 3) display();
        else if (choice == 4) search();
        else if (choice == 5) sortList();
        else if (choice == 6) report();
    } while (choice != 7);
    return 0;
}
