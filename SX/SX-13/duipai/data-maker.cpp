#include <bits/stdc++.h>
#include <time.h>
using namespace std;

int main() {
    printf("10 1");
    srand(clock());
    for(int k=1;k<=10;k++) {
        int a[50];
        int n=50;
        printf("\n50\n");
        for(int i=0;i<n;i++) a[i]=i;
        for(int i=1;i<=50000;i++) {
            int l=rand()%50,r=rand()%50;
            std::swap(a[l],a[r]);
        }
        for(int i=0;i<n;i++) printf("%d ",a[i]);
    }
    return 0;
}