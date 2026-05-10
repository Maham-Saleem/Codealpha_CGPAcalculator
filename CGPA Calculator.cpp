#include <iostream>
#include <fstream>
#include <string>
using namespace std;
struct course 
{
    string name;
    string grade_letter;
    int credit_hours;
};
float getGradePoint(string grade) 
{
    if (grade == "A" || grade == "a") return 4.0;
    if (grade == "A-" || grade == "a-") return 3.7;
    if (grade == "B+" || grade == "b+") return 3.3;
    if (grade == "B" || grade == "b") return 3.0;
    if (grade == "B-" || grade == "b-") return 2.7;
    if (grade == "C+" || grade == "c+") return 2.3;
    if (grade == "C" || grade == "c") return 2.0;
    if (grade == "D" || grade == "d") return 1.0;
    if (grade == "F" || grade == "f") return 0.0;
    return -1; 
}
class semester 
{
  public:
    int semester_no;
    int no_of_courses;
    course* courses;
    semester() 
    {
        courses = NULL;
        semester_no = 0;
        no_of_courses = 0;
    }
    ~semester() 
    {
        if (courses != NULL)
        {
            delete[] courses;
        }
    }
    void inputSemesterData() 
    {
        cout << "Enter semester number: ";
        cin >> semester_no;
        cout << "Enter number of courses: ";
        cin >> no_of_courses;
        if (courses != NULL)
        {
            delete[] courses; 
        }
        courses = new course[no_of_courses];
        cin.ignore();
        for (int i = 0; i < no_of_courses; i++) 
        {
            cout << "Enter course name: ";
            getline(cin >> ws, courses[i].name);
            cout << "Enter letter grade (A, B+, C, etc): ";
            getline(cin >> ws, courses[i].grade_letter);
            while (getGradePoint(courses[i].grade_letter) == -1) 
            {
                cout << "Invalid grade! Re-enter: ";
                getline(cin >> ws, courses[i].grade_letter);
            }
            cout << "Enter course credit hours: ";
            cin >> courses[i].credit_hours;
            cin.ignore();
        }
    }
    float calculateGPA() 
    {
        float total_grade_points = 0;
        int total_credits = 0;
        for (int i = 0; i < no_of_courses; i++) 
        {
            float point = getGradePoint(courses[i].grade_letter);
            total_grade_points += point * courses[i].credit_hours;
            total_credits += courses[i].credit_hours;
        }
        return total_credits > 0 ? total_grade_points / total_credits : 0;
    }
    void displayCourses() 
    {
        cout << "\nSemester " << semester_no << " Course Details:\n";
        for (int i = 0; i < no_of_courses; i++) 
        {
            cout << "Course Name: " << courses[i].name << endl;
            cout << "Grade: " << courses[i].grade_letter << endl;
            cout << "Credit Hours: " << courses[i].credit_hours << endl;
            cout << "---------------------------\n";
        }
    }

    void writeToFile() 
    {
        ofstream fout("cgpa1.txt", ios::app);
        fout << semester_no << " " << no_of_courses << endl;
        for (int i = 0; i < no_of_courses; i++)
        {
            fout << courses[i].name << endl;
            fout << courses[i].grade_letter << " " << courses[i].credit_hours << endl;
        }
        fout.close();
    }
    void readFromFileAndCalculateCGPA() 
    {
        ifstream fin("cgpa1.txt");
        if (!fin)
        {
            cout << "No saved data found.\n";
            return;
        }
        int sem_no, num_courses;
        string name, grade;
        int credit;
        float total_grade_points = 0;
        int total_credits = 0;
        cout << "\n------- Semester-wise Report -------\n";
        while (fin >> sem_no >> num_courses)
        {
            fin.ignore();
            float sem_points = 0;
            int sem_credits = 0;
            for (int i = 0; i < num_courses; i++) {
                getline(fin, name);
                fin >> grade >> credit;
                fin.ignore();
                sem_points += getGradePoint(grade) * credit;
                sem_credits += credit;
            }
            if (sem_credits > 0) {
                float sem_gpa = sem_points / sem_credits;
                cout.setf(ios::fixed);
                cout.precision(2);
                cout << "Semester " << sem_no << " GPA: " << sem_gpa << endl;
            }
            total_grade_points += sem_points;
            total_credits += sem_credits;
        }
        fin.close();
        if (total_credits > 0) 
        {
            float cgpa = total_grade_points / total_credits;
            cout << "Overall CGPA: " << cgpa << endl;
        }
        else 
        {
            cout << "No data found to calculate CGPA.\n";
        }
    }
};
int main() 
{
    semester sem;
    int choice;
    do 
    {
        cout << "\n******* GPA & CGPA Calculator Menu *******\n";
        cout << "1. Enter new semester data\n";
        cout << "2. Display all semester GPA & CGPA\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        if (choice == 1) 
        {
            sem.inputSemesterData();
            sem.displayCourses();
            float gpa = sem.calculateGPA();
            cout.setf(ios::fixed);
            cout.precision(2);
            cout << "GPA for Semester " << sem.semester_no << ": " << gpa << endl;
            sem.writeToFile();
        }
        else if (choice == 2) 
        {
            sem.readFromFileAndCalculateCGPA();
        }
        else if (choice == 3) 
        {
            cout << "Exiting program...\n";
        }
        else 
        {
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);
    return 0;
}
