#include <time.h>
#include <stdio.h>
#include <x86intrin.h>
#include "ex1.h"

long long int sum(int vals[NUM_ELEMS]) {
    clock_t start = clock();

    long long int sum = 0;
    for(unsigned int w = 0; w < OUTER_ITERATIONS; w++) {
        for(unsigned int i = 0; i < NUM_ELEMS; i++) {
            if(vals[i] >= 128) {
                sum += vals[i];
            }
        }
    }
    clock_t end = clock();
    printf("Time taken: %Lf s\n", (long double)(end - start) / CLOCKS_PER_SEC);
    return sum;
}

long long int sum_unrolled(int vals[NUM_ELEMS]) {
    clock_t start = clock();
    long long int sum = 0;

    for(unsigned int w = 0; w < OUTER_ITERATIONS; w++) {
        for(unsigned int i = 0; i < NUM_ELEMS / 4 * 4; i += 4) {
            if(vals[i] >= 128) sum += vals[i];
            if(vals[i + 1] >= 128) sum += vals[i + 1];
            if(vals[i + 2] >= 128) sum += vals[i + 2];
            if(vals[i + 3] >= 128) sum += vals[i + 3];
        }

        // TAIL CASE, for when NUM_ELEMS isn't a multiple of 4
        // NUM_ELEMS / 4 * 4 is the largest multiple of 4 less than NUM_ELEMS
        // Order is important, since (NUM_ELEMS / 4) effectively rounds down first
        for(unsigned int i = NUM_ELEMS / 4 * 4; i < NUM_ELEMS; i++) {
            if (vals[i] >= 128) {
                sum += vals[i];
            }
        }
    }
    clock_t end = clock();
    printf("Time taken: %Lf s\n", (long double)(end - start) / CLOCKS_PER_SEC);
    return sum;
}

long long int sum_simd(int vals[NUM_ELEMS]) {
    clock_t start = clock();
    __m128i _127 = _mm_set1_epi32(127); // This is a vector with 127s in it... Why might you need this?
    long long int result = 0; // This is where you should put your final result!
    /* DO NOT MODIFY ANYTHING ABOVE THIS LINE (in this function) */
    //__m128i sum = _mm_set1_epi32(0);
    for(unsigned int w = 0; w < OUTER_ITERATIONS; w++) {
        /* YOUR CODE GOES HERE */
        __m128i sum = _mm_setzero_si128();
        for(int i=0;i<NUM_ELEMS/4 * 4;i+=4){
            __m128i tmp = _mm_loadu_si128((__m128i *) (vals+i));
            __m128i cmp_res = _mm_cmpgt_epi32(tmp,_127);
            tmp = _mm_and_si128(tmp,cmp_res);
            sum = _mm_add_epi32(sum,tmp);
        }
        /* Hint: you'll need a tail case. */
        int res[4];
        _mm_storeu_si128((__m128i*)res,sum);
        long long int sum1 = res[0] + res[1] + res[2] + res[3];
        for(int i=NUM_ELEMS/4 * 4;i<NUM_ELEMS;i++){
            if(vals[i] > 127){
                sum1 += vals[i];
            }
        }
        result += sum1;
    }

    /* DO NOT MODIFY ANYTHING BELOW THIS LINE (in this function) */
    clock_t end = clock();
    printf("Time taken: %Lf s\n", (long double)(end - start) / CLOCKS_PER_SEC);
    return result;
}

long long int sum_simd_unrolled(int vals[NUM_ELEMS]) {
    clock_t start = clock();
    __m128i _127 = _mm_set1_epi32(127);
    long long int result = 0;
    /* DO NOT MODIFY ANYTHING ABOVE THIS LINE (in this function) */
 
    for(unsigned int w = 0; w < OUTER_ITERATIONS; w++) {
        /* YOUR CODE GOES HERE */
            __m128i sum1 = _mm_set1_epi32(0);
            __m128i sum2 = _mm_set1_epi32(0);
            __m128i sum3 = _mm_set1_epi32(0);
            __m128i sum4 = _mm_set1_epi32(0);
        for(int i=0;i<NUM_ELEMS/16 * 16;i+=16){
            __m128i tmp1 = _mm_loadu_si128((__m128i *) (vals+i));
            __m128i cmp_res1 = _mm_cmpgt_epi32(tmp1,_127);
            tmp1 = _mm_and_si128(tmp1,cmp_res1);
            sum1 = _mm_add_epi32(sum1,tmp1);

            __m128i tmp2 = _mm_loadu_si128((__m128i *) (vals+i+4));
            __m128i cmp_res2 = _mm_cmpgt_epi32(tmp2,_127);
            tmp2 = _mm_and_si128(tmp2,cmp_res2);
            sum2 = _mm_add_epi32(sum2,tmp2);

            __m128i tmp3 = _mm_loadu_si128((__m128i *) (vals+i+8));
            __m128i cmp_res3 = _mm_cmpgt_epi32(tmp3,_127);
            tmp3 = _mm_and_si128(tmp3,cmp_res3);
            sum3 = _mm_add_epi32(sum3,tmp3);

            __m128i tmp4 = _mm_loadu_si128((__m128i *) (vals+i+12));
            __m128i cmp_res4 = _mm_cmpgt_epi32(tmp4,_127);
            tmp4 = _mm_and_si128(tmp4,cmp_res4);
            sum4 = _mm_add_epi32(sum4,tmp4);
        }
        /* Copy your sum_simd() implementation here, and unroll it */

        /* Hint: you'll need 1 or maybe 2 tail cases here. */
        int res[16];
        _mm_storeu_si128((__m128i*)res,sum1);
        _mm_storeu_si128((__m128i*)(res+4),sum2);
        _mm_storeu_si128((__m128i*)(res+8),sum3);
        _mm_storeu_si128((__m128i*)(res+12),sum4);
        for(int i=0;i<16;i++){
            result += res[i];
        }
        for(int i=NUM_ELEMS/16 * 16;i<NUM_ELEMS;i++){
            if(vals[i] > 127){
                result += vals[i];
            }
        }
    }

    /* DO NOT MODIFY ANYTHING BELOW THIS LINE (in this function) */
    clock_t end = clock();
    printf("Time taken: %Lf s\n", (long double)(end - start) / CLOCKS_PER_SEC);
    return result;
}
