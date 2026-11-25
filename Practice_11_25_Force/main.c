#include <math.h>
#include <stdio.h>

#define CABLE_COUNT 4
#define AXIS_COUNT 3
#define NAME_FORMAT "%-9s"
#define FORCE_FORMAT "%8.1f"

// Each row contains Fx, Fy and Fz in newtons.
#define CABLE_1_FORCE {120.0, 50.0, -30.0}
#define CABLE_2_FORCE {-80.0, 140.0, 60.0}
#define CABLE_3_FORCE {45.0, -95.0, 110.0}
#define CABLE_4_FORCE {-60.0, -70.0, -150.0}

double force_magnitude(const double *ptrForce)
{
    double dSumSquares = 0.0;

    for (int nAxis = 0; nAxis < AXIS_COUNT; nAxis++)
    {
        double dComponent = *(ptrForce + nAxis);
        dSumSquares += dComponent * dComponent;
    }
    return sqrt(dSumSquares);
}

void swap_indices(int *ptrLeft, int *ptrRight)
{
    int nTemp = *ptrLeft;
    *ptrLeft = *ptrRight;
    *ptrRight = nTemp;
    return;
}

int find_largest_cable(const double *ptrMagnitude)
{
    int nOrder[CABLE_COUNT] = {0};

    for (int i = 0; i < CABLE_COUNT; i++)
    {
        nOrder[i] = i;
    }

    // Bubble sort the cable indices by decreasing force magnitude.
    for (int nEnd = CABLE_COUNT - 1; nEnd > 0; nEnd--)
    {
        for (int j = 0; j < nEnd; j++)
        {
            if (ptrMagnitude[nOrder[j]] < ptrMagnitude[nOrder[j + 1]])
            {
                swap_indices(&nOrder[j], &nOrder[j + 1]);
            }
        }
    }
    return nOrder[0];
}

void print_force(const char *ptrName, const double *ptrForce, double dMagnitude)
{
    printf(NAME_FORMAT, ptrName);
    for (int nAxis = 0; nAxis < AXIS_COUNT; nAxis++)
    {
        printf(FORCE_FORMAT, ptrForce[nAxis]);
    }
    printf(" |" FORCE_FORMAT "\n", dMagnitude);
    return;
}

int main(void)
{
    const char *ptrCableName[CABLE_COUNT] = {"Cable-1", "Cable-2", "Cable-3", "Cable-4"};
    const double dCableForce[CABLE_COUNT][AXIS_COUNT] = {
        CABLE_1_FORCE, CABLE_2_FORCE, CABLE_3_FORCE, CABLE_4_FORCE
    };
    double dMagnitude[CABLE_COUNT] = {0};
    double dResultant[AXIS_COUNT] = {0};

    printf(NAME_FORMAT "%8s%8s%8s |%8s\n", "Force", "Fx", "Fy", "Fz", "|F| [N]");
    for (int nCable = 0; nCable < CABLE_COUNT; nCable++)
    {
        const double *ptrForce = *(dCableForce + nCable);
        dMagnitude[nCable] = force_magnitude(ptrForce);
        print_force(ptrCableName[nCable], ptrForce, dMagnitude[nCable]);

        // Add signed components along the same axis before taking the magnitude.
        for (int nAxis = 0; nAxis < AXIS_COUNT; nAxis++)
        {
            dResultant[nAxis] += ptrForce[nAxis];
        }
    }

    print_force("Resultant", dResultant, force_magnitude(dResultant));

    int nLargest = find_largest_cable(dMagnitude);
    printf("Largest force : %s (%.1f N)\n", ptrCableName[nLargest], dMagnitude[nLargest]);
    return 0;
}