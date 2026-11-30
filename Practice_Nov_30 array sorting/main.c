#include <stdio.h>
#include <stdlib.h> // rand(), srand(), RAND_MAX 사용을 위한 표준 라이브러리
#include <time.h>   // time() 함수를 이용한 난수 시드 설정

// Practice_11_18 



// 배열의 크기 및 난수 생성 범위
#define ARRAY_SIZE       10
#define MIN_VALUE       (-100)
#define MAX_VALUE        100

// 생성할 데이터의 종류
#define DATA_INTEGER     1
#define DATA_REAL        2

//정렬 방법: 같은 CalcSortArray 함수에서 선택한다.
#define SORT_ASCENDING   1
#define SORT_DESCENDING  2
#define SORT_BOTH        3

// 프로그램 종료 상태
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1


// 두 배열 요소의 값을 교환하는 함수
void swap(double *pa, double *pb)
{
    double dTemp;

    dTemp = *pa;
    *pa = *pb;
    *pb = dTemp;

    return;
}

// 정수 또는 실수 난수로 배열을 채우는 함수 
void GenerateArray(double *pArr, int nSize, int nDataType)
{
    for (int i = 0; i < nSize; i++)
    {
        if (nDataType == DATA_INTEGER)
        {
            // -100 ~ +100 사이의 정수 난수 생성
            *(pArr + i) = MIN_VALUE + rand() % (MAX_VALUE - MIN_VALUE + 1);
        }
        else
        {
            //rand() / RAND_MAX를 이용해 0.0 ~ 1.0의 실수를 만든다.
            *(pArr + i) = MIN_VALUE
                + (MAX_VALUE - MIN_VALUE) * ((double)rand() / RAND_MAX);
        }
    }

    return;
}

// 배열 출력: 정수 모드에서는 소수점을 생략한다.
void PrintArray(const double *pArr, int nSize, int nDataType)
{
    for (int i = 0; i < nSize; i++)
    {
        if (nDataType == DATA_INTEGER)
        {
            printf("%6.0f ", *(pArr + i));
        }
        else
        {
            printf("%8.2f ", *(pArr + i));
        }
    }
    printf("\n");

    return;
}


// 버블 정렬 함수
//SORT_ASCENDING  : 앞의 값이 더 크면 교환 -> 오름차순
//SORT_DESCENDING : 앞의 값이 더 작으면 교환 -> 내림차순
 
void CalcSortArray(double *pArr, int nSize, int nSortOrder)
{
    for (int i = 0; i < nSize - 1; i++)
    {
        for (int j = 0; j < nSize - 1 - i; j++)
        {
            if ((nSortOrder == SORT_ASCENDING && pArr[j] > pArr[j + 1]) ||
                (nSortOrder == SORT_DESCENDING && pArr[j] < pArr[j + 1]))
            {
                swap(&pArr[j], &pArr[j + 1]);
            }
        }
    }

    return;
}

int main(void)
{
    double nArrData[ARRAY_SIZE];
    int nSize = (int)(sizeof(nArrData) / sizeof(nArrData[0]));
    int nDataType;
    int nSortOrder;

    // 실행 시각을 이용해 매 실행마다 다른 난수를 생성한다.
    srand((unsigned int)time(NULL));

    printf("Select data type (1: integer, 2: real): ");
    if (scanf("%d", &nDataType) != 1 ||
        (nDataType != DATA_INTEGER && nDataType != DATA_REAL))
    {
        printf("Error: Select 1 or 2 for data type.\n");
        return EXIT_FAILURE;
    }

    printf("Select sorting order (1: ascending, 2: descending, 3: both): ");
    if (scanf("%d", &nSortOrder) != 1 ||
        (nSortOrder != SORT_ASCENDING &&
         nSortOrder != SORT_DESCENDING &&
         nSortOrder != SORT_BOTH))
    {
        printf("Error: Select 1, 2, or 3 for sorting order.\n");
        return EXIT_FAILURE;
    }

    GenerateArray(nArrData, nSize, nDataType);

    printf("\nBefore Bubble Sort (Random Array)\n");
    PrintArray(nArrData, nSize, nDataType);

    if (nSortOrder == SORT_ASCENDING || nSortOrder == SORT_BOTH)
    {
        CalcSortArray(nArrData, nSize, SORT_ASCENDING);
        printf("\nAfter Ascending Bubble Sort\n");
        PrintArray(nArrData, nSize, nDataType);
    }

    if (nSortOrder == SORT_DESCENDING || nSortOrder == SORT_BOTH)
    {
        CalcSortArray(nArrData, nSize, SORT_DESCENDING);
        printf("\nAfter Descending Bubble Sort\n");
        PrintArray(nArrData, nSize, nDataType);
    }

    return EXIT_SUCCESS;
}

/*
 * Practice_11_18 실습 당시 코드 사용.
 * 
 * 2_상수와 데이터 출력_변수와 데이터 입력연산자
 *  p.14, pp.66-67, pp.70-72, pp.76-78
 *
 * 3_4_5_선택문_반복문_함수
 *  pp.48-49
 *
 * 6_배열_포인터_배열과 포인터와 함수
 *  p.7, p.13, p.32, pp.40-41, pp.47-50, pp.57-60
*/