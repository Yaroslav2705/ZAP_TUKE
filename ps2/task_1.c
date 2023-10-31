#include <stdio.h>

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
       return ((float)(stick_length * human_weight) / (human_weight + car_weight));
       }

   printf("Lift a car : %.2f\n", lift_a_car(stick_length, human_weight, car_weight));
   
    return 0;
}
