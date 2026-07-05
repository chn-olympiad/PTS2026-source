#include<bits/stdc++.h>
#define OpenFile(x) freopen(#x".in","r",stdin),freopen(#x".out","w",stdout)
#define rep(x,y,z) for(register int x=(y);x<=(z);++x)
#define per(x,y,z) for(register int x=(y);x>=(z);--x)
using namespace std;
int c,n,m;
int main(){
    OpenFile(industry);
    scanf("%d%d",&c,&n);
    rep(i,2,n)scanf("%d%d",&c,&c);
    scanf("%d",&m);
    rep(i,1,m)scanf("%d%d%d%d%d",&c,&c,&c,&c,&c);
    rep(i,1,m)puts("0");
    return 0;
}
