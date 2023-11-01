//tasK_1

#include <stdio.h>
#include <math.h>

int main(){

    printf("Enter the stick length: ");
    int stick_length;
    scanf("%d", &stick_length);
    
    printf("Enter the human weight: ");
    int human_weight;
    scanf("%d", &human_weight);

    printf("Enter the car weight: ");
    int car_weight;
    scanf("%d", &car_weight);
   
   float lift_a_car(const int stick_length, const int human_weight, const int car_weight){
       float x = ((float)(stick_length * human_weight) / (human_weight + car_weight)) * 100;
        float y = roundf(x);
            return y / 100;
       }

   printf("Lift a car : %.4f\n", lift_a_car(stick_length, human_weight, car_weight));
   
    return 0;
}

//task_2

#include <stdio.h>
#include <math.h>

int main(){

    printf("Enter a pack price: ");
    float pack_price;
    scanf("%f", &pack_price);

    printf("Enter a rolls count: ");
    int rolls_count;
    scanf("%d", &rolls_count);

    printf("Enter a pieces count: ");
    int pieces_count;
    scanf("%d", &pieces_count);

    float unit_price(const float pack_price, const int rolls_count, const int pieces_count){
        float x = ((pack_price * 100) / (rolls_count * pieces_count)) * 100;
        float y = roundf(x);
        return y/100;
    }   

    printf("%.4f\n", unit_price(pack_price, rolls_count, pieces_count));

    return 0;

}

//task_3

#include <stdio.h>

int main(){
    int price;
    printf("Enter a banknotes: ");
    scanf("%d", &price);
    int noteValues[] = {200, 100, 50, 20, 10};
    int noteCounts[] = {0, 0, 0, 0, 0};

    int bank_notes(const int price){
        if (price < 0){
            return -1;}

        int price_now = price;

        for (int i = 0; i < 5; i++){
            while(price_now >= noteValues[i]){
                noteCounts[i]++;
                price_now -= noteValues[i];
        }}

        if (price_now == 0){
            return noteCounts[0] + noteCounts[1] + noteCounts[2] + noteCounts[3] + noteCounts[4];
        } else {
            return -1;
        }}

    int result = bank_notes(price);

    if(result == -1){
        printf("-1\n");
    } else {
        printf("%d\n", result);
    }

    return 0;
    }

//task_4

#include <stdio.h>

int main(){
    int nod(int x, int y){
        if( y == 0){
            return x;}
        else{
    return nod(y, x % y);}}

    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    if (n < 1){
        printf("Error\n");
    } else {
        int euler(const int n){
            int result = 1;
            for(int i = 2; i < n; i++){
                if(nod(i, n) == 1){
                    result++;
                }
            }           
            return result;
        }       
        printf("%d", euler(n));
    }   
    return 0;
}
