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
        float x = ((pack_price * 100) / ( rolls_count * pieces_count)) * 100;
            float y = roundf(x);
                return y/100;
    }

    printf("Unit price : %.4f\n", unit_price(pack_price, rolls_count, pieces_count));

    return 0;

    }
