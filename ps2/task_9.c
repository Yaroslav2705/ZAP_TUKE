#include <stdio.h>

void podium(const int n, int arr[]) {
   // if (n % 3 != 0) {
     //       printf("Невозможно разделить блок материала на 3 равные части.\n");
       //             return;
         //               }

                            //int height1 = n;
                              //  int height3 = n - 2;
                                //    int height2 = n - 1;
                                 //   int arr[3];
                                        arr[0] = n - 1;
                                            arr[1] = n ;
                                                arr[2] = n - 2;
                                                

                                                }

                                                int main() {
                                                  int arr[3];
                                                        int n;
                                                        printf("N: ");
                                                        scanf("%d", &n);

                                                            podium(n, arr);

                                                                //for (int i = 0; i < 3; i++) {
                                                                  //      printf("%d ", arr[i]);
                                                                    //        }
                                                                                printf("%d\n", podium(n, arr));

                                                                                    return 0;
                                                                                    }

