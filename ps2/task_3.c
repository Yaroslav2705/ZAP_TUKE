#include <stdio.h>

int bank_notes(const int price);

int main() {

    printf("Enter a ban: ");
    int price;
    scanf("%d", &price);
   
    bank_notes(price);

    printf("%d\n", bank_notes(price));
    

    return 0;
    }

int bank_notes(const int price){
    if(price < 0){
        return -1;
        }

    int x[] = {200, 100, 50, 20, 10};
    int y[] = {0, 0, 0, 0, 0};

    int price_now = price;

    for( int a = 0; a < 5 ; a++){
        while(price_now >= x[a]){
            y[a]++;
            price_now -= x[a];
            }
            }

     if(price_now == 0){
        return y[0] + y[1] + y[2] + y[3] + y[4];
     } else {
        return -1;
     }}
