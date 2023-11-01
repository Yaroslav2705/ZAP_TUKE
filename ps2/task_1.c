#include <stdio.h>
#include <math.h>

float lift_a_car(const int stick_length, const int human_weight, const int car_weight);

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
   
   lift_a_car(stick_length, human_weight, car_weight);

   printf("Lift a car : %.4f\n", lift_a_car(stick_length, human_weight, car_weight));
   
    return 0;
}

float lift_a_car(const int stick_length, const int human_weight, const int car_weight){
    float x = ((float)(stick_length * human_weight)/(human_weight + car_weight)) * 100;
        float y = roundf(x);
            return y/100;}
