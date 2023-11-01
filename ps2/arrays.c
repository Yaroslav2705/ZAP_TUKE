#include <stdio.h>
#include <math.h>

float lift_a_car(const int stick_length, const int human_weight, const int car_weight);
float unit_price(const int pack_price, const int rolls_count, const int pieces_count);
int euler (const int n);

int main(){


return 0;

}


float lift_a_car(const int stick_length, const int human_weight, const int car_weight){
    float x = ((float)(stick_length * human_weight) / (human_weight * car_weight)) * 100;
    float y = roundf(x);
    return y/100;}

float unit_price(const float pack_price, const int rolls_count, const int pieces_count){
     float x = ((pack_price * 100) / (rolls_count * pieces_count)) * 100;
     float y = roundf(x);
     return y/100;
     }

int euler (const int n){
    int result = 1;
    for(int i = 2, i < n; i++){
        result++;
        }
        return result;}
