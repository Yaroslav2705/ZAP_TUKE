#include <stdio.h>

int main(){
     
     int n;
     printf("Enter a number: ");
     scanf("%d", &n);

     if ( n < 1){
        printf("Error\n");
     } else {
        int euler(const int n){

        int nod(int x, int y){
            if(y == 0){
                return x;}
            else{
                return nod(y, x % y);}}
        
        int result = 1;

        for (int i = 2; i < n; i++){
          if(nod(i, n) == 1){
            result++;
                }}

          return result;
          }

      printf("%d\n", euler(n));
      }

      return 0;

      }
