#include <stdio.h>

float unit_price(const float pack_price, const int rolls_count, const int pieces_count);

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

    float unit_price = (pack_price * 100) / ( rolls_count * pieces_count);

    printf("Unit price : %.2f\n", unit_price);

    return 0;

    }
