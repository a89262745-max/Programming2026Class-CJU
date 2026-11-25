#include <stdio.h>

#define ENGINE_COUNT 3
#define SAMPLE_COUNT 5
#define EGT_FORMAT "%.1f"

// Each row lists one engine's EGT readings in measurement order (deg C).
#define ENG_A_READINGS {612.5, 618.0, 615.3, 620.1, 616.4}
#define ENG_B_READINGS {605.2, 640.8, 598.7, 652.3, 610.0}
#define ENG_C_READINGS {630.0, 628.4, 633.9, 631.2, 629.5}

void swap(double *ptrLeft, double *ptrRight)
{
    double dTemp = *ptrLeft;
    *ptrLeft = *ptrRight;
    *ptrRight = dTemp;
    return;
}

void bubble_sort(double *ptrData, int nSize)
{
    for (int nEnd = nSize - 1; nEnd > 0; nEnd--)
    {
        for (int j = 0; j < nEnd; j++)
        {
            if (ptrData[j] > ptrData[j + 1])
            {
                swap(&ptrData[j], &ptrData[j + 1]);
            }
        }
    }
    return;
}

int main(void)
{
    double dArrEngA[SAMPLE_COUNT] = ENG_A_READINGS;
    double dArrEngB[SAMPLE_COUNT] = ENG_B_READINGS;
    double dArrEngC[SAMPLE_COUNT] = ENG_C_READINGS;
    double *dEgt[ENGINE_COUNT] = {dArrEngA, dArrEngB, dArrEngC};
    const char *ptrEngineName[ENGINE_COUNT] = {"ENG-A", "ENG-B", "ENG-C"};
    double dRange[ENGINE_COUNT];
    int nLargestEngine = 0;

    printf("Engine");
    for (int j = 0; j < SAMPLE_COUNT; j++)
    {
        printf("\t#%d", j + 1);
    }
    printf("\t| Min\tMax\tRange\n");

    for (int i = 0; i < ENGINE_COUNT; i++)
    {
        double dSorted[SAMPLE_COUNT];
        printf("%s", ptrEngineName[i]);

        // Sort a copy so the table keeps the original measurement order.
        for (int j = 0; j < SAMPLE_COUNT; j++)
        {
            printf("\t" EGT_FORMAT, dEgt[i][j]);
            dSorted[j] = dEgt[i][j];
        }
        bubble_sort(dSorted, SAMPLE_COUNT);

        double dMin = dSorted[0];
        double dMax = dSorted[SAMPLE_COUNT - 1];
        dRange[i] = dMax - dMin;
        printf("\t| " EGT_FORMAT "\t" EGT_FORMAT "\t" EGT_FORMAT "\n",
               dMin, dMax, dRange[i]);

        if (dRange[i] > dRange[nLargestEngine])
        {
            nLargestEngine = i;
        }
    }

    printf("Largest variation : %s (" EGT_FORMAT " deg C)\n",
           ptrEngineName[nLargestEngine], dRange[nLargestEngine]);
    return 0;
}