#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 30
#define MAX_NAME_LEN 64
#define INPUT_FILE "students.txt"

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
    char grade;
} Student;

void sort_by_score_desc(Student arr[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (arr[j].score > arr[i].score) {
                Student temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void assign_grades(Student arr[], int count) {
    if (count <= 0) {
        return;
    }

    int a_limit = (count * 30) / 100;
    int b_limit = (count * 70) / 100;

    for (int i = 0; i < count; i++) {
        if (i < a_limit) {
            arr[i].grade = 'A';
        } else if (i < b_limit) {
            arr[i].grade = 'B';
        } else {
            arr[i].grade = 'C';
        }
    }
}

int main(void) {
    FILE *fp = fopen(INPUT_FILE, "r");
    if (fp == NULL) {
        perror("파일을 열 수 없습니다");
        return 1;
    }

    char names[MAX_STUDENTS][MAX_NAME_LEN];
    int scores[MAX_STUDENTS];
    int count = 0;

    while (count < MAX_STUDENTS &&
           fscanf(fp, "%63s %d", names[count], &scores[count]) == 2) {
        count++;
    }
    fclose(fp);

    Student students[MAX_STUDENTS];
    for (int i = 0; i < count; i++) {
        strcpy(students[i].name, names[i]);
        students[i].score = scores[i];
        students[i].grade = 'C';
    }

    sort_by_score_desc(students, count);
    assign_grades(students, count);

    printf("학점\t점수\t이름\n");
    for (int i = 0; i < count; i++) {
        printf("%c\t%d\t%s\n", students[i].grade, students[i].score, students[i].name);
    }

    return 0;
}