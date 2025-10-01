#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Student {
 int id;
 char name[50];
 char department[50];
 int age;
 int semester; };
struct Faculty {
 int id;
 char name[50];
 char department[50];
 int age;
};
struct Course {
 int code;
 char name[50];
};
void displayStudent(struct Student student) {
 printf("Student ID: %d\n", student.id);
 printf("Name: %s\n", student.name);
 printf("Age: %d\n", student.age);
 printf("Department: %s\n", student.department);
 printf("Semester: %d\n", student.semester);
 printf("\n");
}
void displayFaculty(struct Faculty faculty) {
 printf("Faculty ID: %d\n", faculty.id);
 printf("Name: %s\n", faculty.name);
 printf("Age: %d\n", faculty.age);
 printf("Department: %s\n", faculty.department);
 printf("\n");
}
void displayCourse(struct Course course) {
 printf("Course Code: %d\n", course.code);
 printf("Course Name: %s\n", course.name);
 printf("\n");
}
void addStudent(struct Student *students, int *numStudents, FILE *file) {
 printf("Enter details for the new student:\n");
 students[*numStudents].id = *numStudents + 1;
 printf("Enter name: ");
 scanf(" %[^\n]", students[*numStudents].name);
 printf("Enter age: ");
 scanf("%d", &students[*numStudents].age);
 printf("Enter department: ");
 scanf(" %[^\n]", students[*numStudents].department);
 printf("Enter semester: ");
 scanf("%d", &students[*numStudents].semester);
 fprintf(file, "%d %s %d %s %d\n", students[*numStudents].id, students[*numStudents].name,
 students[*numStudents].age, students[*numStudents].department, 
students[*numStudents].semester);
 (*numStudents)++;
}
void addFaculty(struct Faculty *faculties, int *numFaculties, FILE *file) {
 printf("Enter details for the new faculty member:\n");
 faculties[*numFaculties].id = *numFaculties + 1;
 printf("Enter name: ");
 scanf(" %[^\n]", faculties[*numFaculties].name);
 printf("Enter age: ");
 scanf("%d", &faculties[*numFaculties].age);
 printf("Enter department: ");
 scanf(" %[^\n]", faculties[*numFaculties].department);
 fprintf(file, "%d %s %d %s\n", faculties[*numFaculties].id, faculties[*numFaculties].name,
 faculties[*numFaculties].age, faculties[*numFaculties].department);
 (*numFaculties)++;
}
void addCourse(struct Course *courses, int *numCourses, FILE *file) {
 printf("Enter details for the new course:\n");
 courses[*numCourses].code = *numCourses + 1;
 printf("Enter course name: ");
 scanf(" %[^\n]", courses[*numCourses].name);
 fprintf(file, "%d %s\n", courses[*numCourses].code, courses[*numCourses].name);
 (*numCourses)++;
}
void displayAllStudents(struct Student *students, int numStudents) {
 printf("\nStudent Details:\n");
 for (int i = 0; i < numStudents; i++) {
 displayStudent(students[i]);
 }
}
void displayAllFaculties(struct Faculty *faculties, int numFaculties) {
 printf("\nFaculty Details:\n");
 for (int i = 0; i < numFaculties; i++) {
 displayFaculty(faculties[i]);
 }
}
void displayAllCourses(struct Course *courses, int numCourses) {
 printf("\nCourse Details:\n");
 for (int i = 0; i < numCourses; i++) {
 displayCourse(courses[i]);
 }
}
void searchStudent(struct Student *students, int numStudents, int searchId) {
 for (int i = 0; i < numStudents; i++) {
 if (students[i].id == searchId) {
 printf("Student found:\n");
 displayStudent(students[i]);
 return;
 }
 }
 printf("Student with ID %d not found.\n", searchId);
}
void searchFaculty(struct Faculty *faculties, int numFaculties, int searchId) {
 for (int i = 0; i < numFaculties; i++) {
 if (faculties[i].id == searchId) {
 printf("Faculty member found:\n");
 displayFaculty(faculties[i]);
 return;
 }
 }
 printf("Faculty member with ID %d not found.\n", searchId);
}
int main() {
 int numStudents = 0;
 int numFaculties = 0;
 int numCourses = 0;
 struct Student students[100];
 struct Faculty faculties[100];
 struct Course courses[100];
 int choice;
 FILE *file = fopen("university_data.txt", "a+"); if (file == NULL) {
 perror("Error opening file");
 return -1;
 }
 while (fscanf(file, "%d %s %d %s %d", &students[numStudents].id, students[numStudents].name,
 &students[numStudents].age, students[numStudents].department, 
&students[numStudents].semester) != EOF) {
 numStudents++;
 }
 while (fscanf(file, "%d %s %d %s", &faculties[numFaculties].id, faculties[numFaculties].name,
 &faculties[numFaculties].age, faculties[numFaculties].department) != EOF) {
 numFaculties++;
 }
 while (fscanf(file, "%d %s", &courses[numCourses].code, courses[numCourses].name) != EOF) {
 numCourses++;
 }
 do {
 printf("\nUniversity Management System Menu:\n");
 printf("1. Add Student\n");
 printf("2. Add Faculty\n");
 printf("3. Add Course\n");
 printf("4. Display All Students\n");
 printf("5. Display All Faculties\n");
 printf("6. Display All Courses\n");
 printf("7. Search Student by ID\n");
 printf("8. Search Faculty by ID\n");
 printf("0. Exit\n");
 printf("Enter your choice: ");
 scanf("%d", &choice);
 switch (choice) {
 case 1:
 addStudent(students, &numStudents, file);
 break;
 case 2:
 addFaculty(faculties, &numFaculties, file);
 break;
 case 3:
 addCourse(courses, &numCourses, file);
 break;
 case 4:
 displayAllStudents(students, numStudents);
 break;
 case 5:
 displayAllFaculties(faculties, numFaculties);
 break;
 case 6:
 displayAllCourses(courses, numCourses);
 break;
 case 7:
 // Search for a student by ID
 printf("Enter student ID to search: ");
 int searchStudentId;
 scanf("%d", &searchStudentId);
 searchStudent(students, numStudents, searchStudentId);
 break;
 case 8:
 // Search for a faculty member by ID
 printf("Enter faculty member ID to search: ");
 int searchFacultyId;
 scanf("%d", &searchFacultyId);
 searchFaculty(faculties, numFaculties, searchFacultyId);
 break;
 case 0:
 printf("Exiting the program.\n");
 break;
 default:
 printf("Invalid choice. Please try again.\n");
 break;
 }
} while (choice != 0);
 fclose(file);
 return 0;
}
