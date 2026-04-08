#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h> // memset, strcpy, strcspn 사용

typedef struct {
    char name[50];
    int id;
    int score;
} Student;

int main()
{
    int N;
    printf("N 입력: ");
    scanf("%d", &N);

   
    Student* students = (Student*)malloc(sizeof(Student) * N);

    
    FILE* fp;
    fp = fopen("C:\\Users\\안정환\\Desktop\\c++\\ConsoleApplication5\\ConsoleApplication5\\name_list.txt", "r");

    if (fp == NULL) {
        printf("Fail to open\n");
        free(students);
        return 0;
    }

    char file_buff[50];
    int count = 0;

   
    while (fgets(file_buff, sizeof(file_buff), fp) != NULL && count < N) {

       
        file_buff[strcspn(file_buff, "\r\n")] = '\0';

        strcpy(students[count].name, file_buff);

        students[count].id = count + 1;
        students[count].score = rand() % 100 + 1;

       
        memset(file_buff, 0, sizeof(file_buff));

        count++;
    }
    fclose(fp);


    printf("학생 \n", count);
    for (int i = 0; i < count; i++) {
        printf("이름: %s | 학번: %d | 성적: %d\n",
            students[i].name, students[i].id, students[i].score);
    }

   
    int max_idx = 0, min_idx = 0;
    int sum = 0;

    for (int i = 0; i < N; i++) {
        sum += students[i].score;
        if (students[i].score > students[max_idx].score) max_idx = i;
        if (students[i].score < students[min_idx].score) min_idx = i;
    }

    printf("최고점 학생: %s (학번: %d, 점수: %d)\n",
        students[max_idx].name, students[max_idx].id, students[max_idx].score);
    printf("최저점 학생: %s (학번: %d, 점수: %d)\n",
        students[min_idx].name, students[min_idx].id, students[min_idx].score);
    printf("전체 평균: %.2f\n", (double)sum / N);

    free(students);

    return 0;
}