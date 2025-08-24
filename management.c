#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Student {
    int rollNo;
    char name[50];
    struct Student *next;
};
struct Course {
    char courseName[50];
    struct Student *head;
    struct Course *next;
};
struct Student* createStudent(int rollNo, char name[]) {
    struct Student* newStudent = (struct Student*)malloc(sizeof(struct Student));
    newStudent->rollNo = rollNo;
    strcpy(newStudent->name, name);
    newStudent->next = NULL;
    return newStudent;
}

struct Course* createCourse(char courseName[]) {
    struct Course* newCourse = (struct Course*)malloc(sizeof(struct Course));
    strcpy(newCourse->courseName, courseName);
    newCourse->head = NULL;
    newCourse->next = NULL;
    return newCourse;
}
void addStudent(struct Course *course, int rollNo, char name[]) {
    struct Student *newStudent = createStudent(rollNo, name);
    newStudent->next = course->head;
    course->head = newStudent;
    printf("✅ Student %s (Roll: %d) added to %s\n", name, rollNo, course->courseName);
}
void dropStudent(struct Course *course, int rollNo) {
    struct Student *temp = course->head, *prev = NULL;

    while (temp != NULL && temp->rollNo != rollNo) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("❌ Student Roll %d not found in %s\n", rollNo, course->courseName);
        return;
    }
    if (prev == NULL) {
        course->head = temp->next;
    } else {
        prev->next = temp->next;
    }
    printf("🗑 Student Roll %d removed from %s\n", rollNo, course->courseName);
    free(temp);
}
void searchStudent(struct Course *course, int rollNo) {
    struct Student *temp = course->head;
    while (temp != NULL) {
        if (temp->rollNo == rollNo) {
            printf("🔎 Found Student: %s (Roll %d) in %s\n", temp->name, temp->rollNo, course->courseName);
            return;
        }
        temp = temp->next;
    }
    printf("❌ Student Roll %d not found in %s\n", rollNo, course->courseName);
}
void displayStudents(struct Course *course) {
    struct Student *temp = course->head;
    printf("\n📘 Students in %s:\n", course->courseName);
    if (temp == NULL) {
        printf("No students enrolled.\n");
        return;
    }
    while (temp != NULL) {
        printf("➡ Roll: %d, Name: %s\n", temp->rollNo, temp->name);
        temp = temp->next;
    }
}
void reverseStudents(struct Course *course) {
    struct Student *prev = NULL, *curr = course->head, *next = NULL;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    course->head = prev;
    printf("🔄 Student list for %s reversed.\n", course->courseName);
}
int countStudents(struct Course *course) {
    int count = 0;
    struct Student *temp = course->head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}
int main() {
    struct Course *cse = createCourse("CSE");
    struct Course *ece = createCourse("ECE");

    addStudent(cse, 101, "Alice");
    addStudent(cse, 102, "Bob");
    addStudent(ece, 201, "Charlie");

    displayStudents(cse);
    displayStudents(ece);

    searchStudent(cse, 102);
    dropStudent(cse, 101);

    displayStudents(cse);
    printf("Total students in %s: %d\n", cse->courseName, countStudents(cse));
    reverseStudents(cse);
    displayStudents(cse);
    return 0;
}