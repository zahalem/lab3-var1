#include <stdio.h>
#include <stdlib.h>
#include "operations.h"
#define MAX_LEN 1024

int main(void){
    printf("Введите числа через пробел: ");
    char str[MAX_LEN];
    if (fgets(str, MAX_LEN, stdin) == NULL){
        printf("\nВвод закрыт (конец файла). Программа завершает работу.\n");
        exit(0);
    }
    printf("%s", str);

    int count = 0;
    double *data = parse_row(str, &count);
    if (data == NULL){
        return 0;
    }
    printf("Считанные числа: ");
    for (int n = 0; n < count; n++){
        printf("%f ", data[n]);
    }
    printf("%f", data[0]);
    free(data);
    return 0;
}