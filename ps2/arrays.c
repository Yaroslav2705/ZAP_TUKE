#include <stdio.h>
#include <math.h>

int main(){
    printf("Choice a task (1, 2, 3, 4) : ");
    int choice;
    scanf("%d", &choice);

    if(choice == 1){
        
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
            float x = ((float)(stick_length * human_weight)/(human_weight + car_weight)) * 100;
            float y = roundf(x);
            return y/100;
        }

        printf("%.4f\n", lift_a_car(stick_length, human_weight, car_weight));

        }

    if(choice == 2){
        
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

        }

    if(choice == 3){
        
        int price;
        printf("Enter a banknotes: ");
        scanf("%d", &price);
        int x[] = {200, 100, 50, 20, 10};
        int y[] = {0, 0, 0, 0, 0};

            int bank_notes(const int price){
                if (price < 0){
                    return -1;}

                int price_now = price;

                for (int i = 0; i < 5; i++){
                    while(price_now >= x[i]){
                        y[i]++;
                            price_now -= x[i];
                }}

                if (price_now == 0){
                    return y[0] + y[1] + y[2] + y[3] + y[4];
                } else {
                    return -1;
                }}

            int result = bank_notes(price);

            printf("%d\n", result);
            

    }
        
    if(choice == 4){
        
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
            printf("%d\n", euler(n));
        }   
        }

        return 0;
        }
