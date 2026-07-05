#include <bits/stdc++.h>
using namespace std;
const int N=255;
mt19937 rnd((random_device())());

int main() {
    freopen("data.in","w",stdout);
    int T=rnd()%1000+1;
    printf("0 %d\n",T);
    while(T--) {
        int n=rnd()%15+1;
        int m=rnd()%n+1;
        printf("%d %d\n",n,m);
        int V=rnd()%4+1;
        for(int i=1;i<=n;i++) printf("%d ",rnd()%V);printf("\n");
        for(int i=1;i<=m;i++) printf("%d ",rnd()%V);printf("\n");
    }
    return 0;
}
