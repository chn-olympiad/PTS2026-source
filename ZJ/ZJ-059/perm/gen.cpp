#include<bits/stdc++.h>
#include"perm.h"
#define fr(i,l,r) for(int i=l;i<=r;i++)
#define gr(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
const int N=3e4+10;
inline int read(){
    int x=0;char ch=getchar();bool fg=0;
    while(!isdigit(ch)) fg|=(ch=='-'),ch=getchar();
    while(isdigit(ch)) x=(x<<3)+(x<<1)+ch-'0',ch=getchar();
    return fg?(~(x-1)):x;
}
int a[N];
signed main(){
    freopen("perm3.in","w",stdout);
    int n=500,T=20;
    srand(time(0));
    printf("%d %d\n",0,T);
    while(T--){
        fr(i,0,n-1) a[i]=i;
        random_shuffle(a,a+n);
        printf("%d\n",n);
        fr(i,0,n-1) printf("%d ",a[i]);puts("");
    }
    return 0;
}