#include <stdio.h>
#include <math.h>

float lift_a_car(const int stick_length, const int human_weight, const int car_weight);
float unit_price(const float pack_price, const int rolls_count, const int pieces_count);
int bank_notes(const int price);
int euler(const int n);
int find_missing_number(const int n, const int arr[]);
int array_min(const int input_array[], const int array_size);
int array_max(const int input_array[], const int array_size);
void podium(const int n, int arr[]);
int factorize_count(const int n);
int unsigned long sum_squared(const int line);

int main(){

    int heights[3];

    printf("N: ");
    int n;
    scanf("%d", &n);

    podium(n, heights);
    for (int i = 0; i < 3; i++){
        printf("%d ", heights[i]);
        }

    printf("\n");

       

return 0;

}


float lift_a_car(const int stick_length, const int human_weight, const int car_weight){
    float x = ((float)(stick_length * human_weight) / (human_weight + car_weight)) * 100;
    float y = roundf(x);
    return y/100;}

float unit_price(const float pack_price, const int rolls_count, const int pieces_count){
     float x = ((float)(pack_price * 100) / (rolls_count * pieces_count)) * 100;
     float y = roundf(x);
     return y/100;
     }

int euler(const int n){
    int nod(int x, int y){
        if(y == 0){
            return x;}
         else{
            return nod(y, x % y);}}

     int result = 1;
     for (int i = 2; i < n; i++){
        if(nod(i, n) == 1){
            result++ ;
            }}
     return result;}

int bank_notes(const int price){
    if(price < 0){
        return -1;
        }

     int x[] = {200, 100, 50, 20, 10};
     int y[] = {0, 0, 0, 0, 0};

     int price_now = price;

     for (int a = 0; a < 5; a++){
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

int find_missing_number(const int n, const int arr[]){
    int nn = 0;

    for(int a = 0; a < n; a++){
        nn += arr[a];
    }

    int nn_now = (n * (n + 1)) / 2;

    return nn_now - nn;
    }

int array_min(const int input_array[], const int array_size){
    if(input_array == NULL){
        return -1;}

    int min = input_array[0];

    for (int i = 1; i < array_size; i++){
        if(input_array[i] < min){
            
            min = input_array[i];
            }}
            return min;}

int array_max(const int input_array[], const int array_size){
    if(input_array == NULL){
        return -1;}

    int max = input_array[0];

    for(int i = 1; i < array_size; i++){
        if(input_array[i] > max){
            max = input_array[i];
            }
            }
            return max;}

void podium(const int n, int arr[]){
     int N = ceil(n/3);

     arr[0] = N;
     arr[1] = n - N - (N - 1);
     arr[2] = N - 1;
}

int factorize_count(const int n){
    int x = 2;
    int y = 0;
    int z = 0;

    int num = n;

    while(num > 1){
        if(x == 0){
            break;}
        if(num % x == 0){
            if(x != y){
                z++;
                }
            y = x;
            num /= x;
        } else {
            x++;
            }
            }
            return z;
            }

int unsigned long sum_squared(const int line){
    int N=line+1,i=0;
        unsigned long j=0, l=0;
        unsigned long n=0,d=0;

 

    for (i = 0; i <N+1; i ++)
    {
    
    for (j = 0, l = i, n = 1; j < i; j ++, l --, n = n * l / j)
      if(i==N)
      {
        d=d+(n*n);
        }
   
  } 

  return d;
}
