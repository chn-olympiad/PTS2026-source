#include <bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
const int maxn=30005;
int T=10,n=4000;
int a[maxn];
int main(){
    printf("0 %d\n",T);
    while(T--){
        printf("%d\n",n);
        for(int i=1;i<=n;++i) a[i]=i;
        shuffle(a+1,a+n+1,rnd);
        for(int i=1;i<=n;++i){
            printf("%d%c",a[i]-1," \n"[i==n]);
        }
    }
    return 0;
}