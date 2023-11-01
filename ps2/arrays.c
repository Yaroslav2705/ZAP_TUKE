#include <stdio.h>
#include <math.h>

float lift_a_car(const int stick_length, const int human_wight, const int car_weight);
float unit_price(const float pack_price, const int rolls_count, const int pieces_count);


int main(){
        
        //task_1
        
        printf("Enter the stick length: ");
        int stick_length;
        scanf("%d", &stick_length);

        printf("Enter the human weight: ");
        int human_weight;
        scanf("%d", &human_weight);

        printf("Enter the car weight: ");
        int car_weight;
        scanf("%d", &car_weight);

        float lift_a_car = (roundf(((float)(stick_length * human_weight)/(human_weight + car_weight)) * 100))/100;
            
        printf("%.4f\n", lift_a_car);
                
        //task_2

        printf("Enter a pack price: ");
        float pack_price;
        scanf("%f", &pack_price);

        printf("Enter a rolls count: ");
        int rolls_count;
        scanf("%d", &rolls_count);

        printf("Enter a pieces count: ");
        int pieces_count;
        scanf("%d", &pieces_count);

        float unit_price = (roundf((float)((pack_price * 100) / (rolls_count * pieces_count)) * 100))/100;
         
        printf("%.4f\n", unit_price);
        
        //task_3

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
            
    //task_4
        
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
        

        return 0;
        }
