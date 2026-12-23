
#include <stdio.h>
#define MAX 100

int main(void)
{
    int r, c, i, j, k = 0, x;
    static int t[MAX * MAX + 1][3];

    printf("Enter rows and columns: ");
    if (scanf("%d %d", &r, &c) != 2 || r < 1 || r > MAX || c < 1 || c > MAX) {
        printf("Invalid size.\n");
        return 1;
    }

    printf("Enter the grid (0 or 1):\n");
    for (i = 0; i < r; i++)
        for (j = 0; j < c; j++) {
            if (scanf("%d", &x) != 1 || (x != 0 && x != 1)) {
                printf("Invalid value.\n");
                return 1;
            }
            if (x == 1) {
                k++;
                t[k][0] = i;
                t[k][1] = j;
                t[k][2] = x;
            }
        }

    t[0][0] = r;
    t[0][1] = c;
    t[0][2] = k;

    printf("\nRow  Column  Value\n");
    for (i = 0; i <= k; i++)
        printf("%3d %7d %6d\n", t[i][0], t[i][1], t[i][2]);

    printf("\nFor a 1000 x 1000 grid with 0.5%% flagged cells:\n");
    printf("Full matrix : %d bytes\n", 1000 * 1000 * 4);
    printf("Triplet form: %d bytes\n", (5000 + 1) * 3 * 4);
    return 0;
}