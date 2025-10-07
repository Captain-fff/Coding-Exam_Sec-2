#include <stdio.h>
#include <ctype.h>
//f1: Base Fee
double bf(char c[], int n) {
    double f = 0.0;
    for (int i = 0; i < n; i++) {
        if (c[i] == 'O') f += 15.0;
        else if (c[i] == 'B') f += 40.0;
        else if (c[i] == 'A') f += 20.0;
    } 
    return f;
}

//f2: Final Fee
double f2(double b, double v, char c[], int n) {
    double final = b;
    int online = 0;

    for (int i = 0; i < n; i++) {
        if (c[i] == 'B') final += 0.20 * b;
        else if (c[i] == 'A') final -= 0.10 * b;
        if (c[i] == 'O') online = 1;
    }

    if (v > 50000.0 && online) {
        final += 0.05 * final;
    }
    return final;
}

int main() {
    int n, i; double v, b, final, rate;
    
    printf("*** Transaction Fee Calculator ***\nN (3-12): ");
    scanf("%d", &n);
    char ch[n];

    for (i = 0; i < n; i++) {
        printf("T%d (O,B,A): ", i + 1);
        scanf(" %c", &ch[i]);
        ch[i] = toupper(ch[i]);
    }

    printf("Total Value: ");
    scanf("%lf", &v);

    b = f1(ch, n);
    final = f2(b, v, ch, n);
    rate = ((final - b) / b) * 100.0;
    
    printf("\n--- Fee Summary ---\nTransactions Made (%d): ", n);
    for (i = 0; i < n; i++) {
        printf("%c%s", ch[i], (i < n - 1 ? ", " : ""));
    }
}