#include <bits/stdc++.h>
using namespace std;
const int N=3e4;
mt19937 rnd((random_device())());

int p[N];

int main() {
    freopen("perm.in","w",stdout);
    int T=10;
    printf("0 %d\n",T);
    while(T--) {
        int n=rnd()%((int)500-1)+2;
        for(int i=0;i<n;i++) p[i]=i;
        printf("%d\n",n);
        shuffle(p,p+n,rnd);
        for(int i=0;i<n;i++) printf("%d ",p[i]);printf("\n");
    }
    return 0;
}
