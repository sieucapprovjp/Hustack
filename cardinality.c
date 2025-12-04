#include <stdio.h>

int main() {
    int n,m;
    scanf("%d %d",&n,&m);
    int a[n],b[m];
    for (int i=0;i<n;i++) {
        scanf("%d",&a[i]);
    }
    for (int i=0;i<m;i++) {
        scanf("%d",&b[i]);
    }
    int count =0;
    for (int i=0;i<n;i++) {
        int j;
        for (j =i;j <m;j++) {
            if (a[i] == b[j]) count++;
        }
        for (j=0;j < i;j++) {
            if (a[i] == b[j]) count++;
        }
    }
    printf("%d",count);
}