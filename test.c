#include <stdio.h>
#include <math.h>
#include <stdlib.h>



extern void sme_add_float_arrays(float *A, float *B, float *C, int N);



int main()
{
    float* smeInputx = aligned_alloc(64, 32);
    float* smeInputy = aligned_alloc(64, 32);
    float* smeResult = aligned_alloc(64, 32);


    for(int i = 0; i < 32; ++i)
    {
        smeInputx[i] = (float)(i + 1);
        smeInputy[i] = (float)(32 - i);
    }

    sme_add_float_arrays(smeInputx, smeInputy, smeResult, 32);



    int errors = 0;

    for(int i = 0; i < 32; ++i)
    {
        float expected = smeInputx[i] + smeInputy[i];

        if(fabsf(smeResult[i] - expected) > 1e-6f)
        {
            printf("Error at index %d: got %f, expected %f\n", i, smeResult[i], expected);
        }
    }   

    return errors != 0;
    

}