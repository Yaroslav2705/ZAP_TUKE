#include <stdio.h>

int main() {
    int price;
    printf("Enter a banknotes: ");
    scanf("%d", &price);
    int noteValues[] = {200, 100, 50, 20, 10};
    int noteCounts[] = {0, 0, 0, 0, 0};
    

    int bank_notes(const int price) {
    if (price < 0) {
    return -1;
    }
    
    int price_now = price;

    for (int i = 0; i < 5; i++) {
    while (price_now >= noteValues[i]) {
    noteCounts[i]++;
    price_now -= noteValues[i];
    }
    }

    if (price_now == 0) {
    return noteCounts[0] + noteCounts[1] + noteCounts[2] + noteCounts[3] + noteCounts[4];
    } else {
    return -1;
    }
    }

    int result = bank_notes(price);

    if (result == -1) {
    printf("-1\n");
    } else {
    printf("%d\n", result);
    }

    return 0;
    }
