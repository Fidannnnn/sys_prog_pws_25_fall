#include <stdio.h>

double perimeter(double r);
double area(double r);

int main(void) {
    double r;
    if (printf("Radius: ") < 0) return 1;
    if (scanf("%lf", &r) != 1 || r < 0) {
        fprintf(stderr, "Invalid radius.\n");
        return 1;
    }

    printf("Perimeter: %.6f\n", perimeter(r));
    printf("Area:      %.6f\n", area(r));
    return 0;
}
