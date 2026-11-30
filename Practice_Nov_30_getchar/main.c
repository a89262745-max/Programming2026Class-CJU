#include <stdio.h>

int num, grade;

int main(void)
{
    printf("학번 입력: ");
    scanf("%d", &num);

    getchar(); // Enter 키 소모

    printf("학점 입력: ");
    grade = getchar();

    printf("학번: %d, 학점: %c", num, grade);
    
}