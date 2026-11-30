#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Ref. 2_상수와 데이터 출력_변수와 데이터 입력연산자, p.14
// 배열의 크기 및 난수 생성 범위
#define ARRAY_SIZE 10
#define MIN_VALUE (-100)
#define MAX_VALUE 100

// 생성할 데이터의 종류
#define DATA_INTEGER 1
#define DATA_REAL 2

// 정렬 방법: 같은 CalcSortArray 함수에서 선택
#define ARRAY_END_COUNT 2

// 프로그램 종료 상태
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

// Ref. Practice_11_18: swap()
// 두 배열 요소의 주소를 전달받아 값을 교환
void swap(double *pta, double *ptb)
{
    double dTemp;

    dTemp = *pta;
    *pta = *ptb;
    *ptb = dTemp;

    return;
}


// 표준 C 라이브러리를 이용한 난수 생성
void GenerateArray(double *ptArr, int nSize, int nDataType)
{
    for (int i = 0; i < nSize; i++)
    {
        if (nDataType == DATA_INTEGER)
        {
            // 나머지 연산자로 정수 난수의 범위를 제한
            ptArr[i] = MIN_VALUE
                + rand() % (MAX_VALUE - MIN_VALUE + 1);
        }
        else
        {
            // 실수형으로 변환한 난수를 지정된 범위로 변환
            ptArr[i] = MIN_VALUE
                + (MAX_VALUE - MIN_VALUE)
                * ((double)rand() / RAND_MAX);
        }
    }

    return;
}

// Ref. Practice_11_18 및 앞선 Practice_11_30
// Ref. 6_배열_포인터_배열과 포인터와 함수, p.7
// ptArr[i] == *(ptArr + i)
void PrintArray(const double *ptArr, int nSize, int nDataType)
{
    for (int i = 0; i < nSize; i++)
    {
        if (nDataType == DATA_INTEGER)
        {
            printf("%.0f ", *(ptArr + i));
        }
        else
        {
            printf("%.2f ", *(ptArr + i));
        }
    }

    printf("\n");

    return;
}

// Ref. Practice_11_18: swap()
// Ref. 6_배열_포인터_배열과 포인터와 함수, p.7
// 배열의 양 끝에서부터 대응하는 요소를 교환
// 배열 크기의 절반만큼 반복하여 역순으로 배치
// 버블 정렬과 달리 값의 대소 비교는 수행 X
void CalcInverseArray(double *ptArr, int nSize)
{
    for (int i = 0; i < nSize / ARRAY_END_COUNT; i++)
    {
        swap(&ptArr[i], &ptArr[nSize - 1 - i]);

        // 동일한 포인터 연산 문법
        // swap(ptArr + i, ptArr + nSize - 1 - i);
    }

    return;
}

int main(void)
{
    double dArrData[ARRAY_SIZE];

    int nSize = (int)(sizeof(dArrData) / sizeof(dArrData[0]));
    int nDataType;

    // 현재 시각을 난수 생성기의 시드로 사용
    srand((unsigned int)time(NULL));

    printf("Select data type (%d: Integer, %d: Real): ",
           DATA_INTEGER, DATA_REAL);

    // 입력에 대한 예외 처리
    if (scanf("%d", &nDataType) != 1 ||
        (nDataType != DATA_INTEGER && nDataType != DATA_REAL))
    {
        printf("Error: Invalid data type.\n");
        return EXIT_FAILURE;
    }

    // 난수 배열 생성
    GenerateArray(dArrData, nSize, nDataType);

    // 역순 계산 이전 배열 출력
    printf("\nBefore Inverse\n");
    PrintArray(dArrData, nSize, nDataType);

    // 배열 역순 배치
    CalcInverseArray(dArrData, nSize);

    // 역순 계산 이후 배열 출력
    printf("\nAfter Inverse\n");
    PrintArray(dArrData, nSize, nDataType);

    return EXIT_SUCCESS;
}