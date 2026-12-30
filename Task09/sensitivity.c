#include <stdio.h>
static double f(double h1, double h2){return h1*1 + (1-h1)*(h2*100 + (1-h2)*100000);}
int main(void)
{
    double c[3][2] = {{.90,.990},{.98,.999},{.99,.9999}};
    printf("case A parts (ns): cache %.1f, memory %.1f, SSD %.1f\n",
           .9*1, .1*.99*100, .1*.01*100000);
    for (int i = 0; i < 3; i++) {
        double h1 = c[i][0], h2 = c[i][1], base = f(h1,h2);
        double h1up = h1 + .01 > 1 ? 1 : h1 + .01;
        double h2up = h2 + .001 > 1 ? 1 : h2 + .001;
        printf("case %c: base %.3f | cache +1 point saves %.3f | memory +0.1 point saves %.3f\n",
               'A'+i, base, base - f(h1up,h2), base - f(h1,h2up));
    }
    return 0;
}
