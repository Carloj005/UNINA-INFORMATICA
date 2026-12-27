/*Un programma che controlli se un numero intero è pari o dispari*/
/*Questo è un file di esempio a scopo didattico.*/
#include <stdio.h>

int main(void){
    int n,x;
    int resto,condRipeti=1;
    do {
        printf("Dammi il numero n:");
        scanf("%d",&n);
        resto=n%2;
        if (resto==0) {
            printf("Pari!\n");
        } 
        else {
            printf("Dispari!\n");
        }
        printf("Vuoi continuare? (SI=1,NO=0)");
        scanf("%d",&condRipeti);        
    } while(condRipeti==1);
    return 0;
}

