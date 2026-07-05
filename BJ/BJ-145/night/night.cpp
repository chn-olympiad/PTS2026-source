#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll k=20,M=1e3+10;
ll a[M],b[M],p[k],c,t,n,m,f;
void dfs(ll l,ll r){
    if(f) return;
    if(r-l+1==m){
        for(ll i=1;i<=m;i++)
        if(b[i+k]!=a[l+i-1]) return;
        f=1,printf("Yes\n");
        for(ll i=n-1;i>=m;i--)
        printf("%lld ",p[i]);
        return;
    }
    ll t=a[l-1]; a[l-1]=a[r]^a[r-1];
    p[r-l]=2,dfs(l-1,r-2),a[l-1]=t;
    t=a[r+1]; a[r+1]=a[l]^a[l+1];
    p[r-l]=1,dfs(l+2,r+1),a[r+1]=t;
}
int main(){
    //junior 3 t1 100pts qwq else AFO
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    while(t--){
        scanf("%lld%lld",&n,&m),f=0;
        for(ll i=1;i<=n;i++)
        scanf("%lld",&a[i+k]);
        for(ll i=1;i<=m;i++)
        scanf("%lld",&b[i+k]);
        if(n<20) dfs(k+1,k+n);
        if(!f) printf("No");
        printf("\n");
    }
    return 0;
}
