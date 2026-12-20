#include <stdio.h>
int main(void){
    int n [10] = { 32 ,123 ,13, 76 ,56 ,345 ,232 ,1353 , 32, 3 };
    float sum = 0;
    float avg = 0;
    for (int i = 0; i<10; i++){
        sum = sum + n[i];
    }
    printf ("Sum is: %f\n", sum);
    avg = sum / 10;
    printf ("\nAverage is: %f\n", avg);
}