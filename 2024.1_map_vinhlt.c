#include <stdio.h>

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    float x[n], y[n];
    int count_x=0,count_y=0
    float min_x = 1e9, max_x = -1e9;
    float min_y = 1e9, max_y = -1e9;
    for (int i = 0; i < n; i++) {
        scanf("%f %f", &x[i], &y[i]);
    }
    for (int i = 0; i < n; i++) {
        if (x[i] < min_x) min_x = x[i];
        if (x[i] > max_x) max_x = x[i];
        if (y[i] < min_y) min_y = y[i];
        if (y[i] > max_y) max_y = y[i];
    }
    float doc_1[m],ngang_1[m];
    float doc_2[m],ngang_2[m];
    for (int i=0;i<m;i++) {
        int thoa_man_x=0,thoa_man_y=0;
        scanf("%f %f %f %f",&doc_1[i],&ngang_1[i],&doc_2[i],&ngang_2[i]);
        
    }
    return 0;
}
