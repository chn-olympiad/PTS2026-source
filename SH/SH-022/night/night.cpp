#include<bits/stdc++.h>
#define N 251
using namespace std;
typedef long long ll;
ll n,m,a[N],b[N],ans[N];
bool dfs(ll l,ll r,ll len){
    if(len==m){
        for(ll i=l;i<=r;i++)
            if(b[i-l+1]!=a[i]) return 0;
        return 1;
    }
    ll v1=a[l],v2=a[l+1];
    a[l+1]=a[l]=0; a[r+1]=v1^v2;
    bool flag=dfs(l+2,r+1,len-1);
    if(flag){
        ans[n-len+1]=1;
        return 1;
    }
    a[r+1]=0; a[l]=v1; a[l+1]=v2;
    v1=a[r]; v2=a[r-1];
    a[r]=a[r-1]=0; a[l-1]=v1^v2;
    flag=dfs(l-1,r-2,len-1);
    if(flag){
        ans[n-len+1]=2;
        return 1;
    }
    a[r]=v1; a[r-1]=v2; a[l-1]=0;
    return 0;
}
void input(){
    scanf("%lld %lld",&n,&m);
    for(ll i=1;i<=n;i++) scanf("%lld",&a[i]);
    for(ll i=1;i<=m;i++) scanf("%lld",&b[i]);
}
void solveBF(){
    if(n==m){
        for(ll i=1;i<=n;i++)
            if(a[i]!=b[i]){
                printf("No\n");
                return;
            }
        printf("Yes\n\n"); return;
    }
    bool flag=dfs(1,n,n);
    if(!flag){
        printf("No\n");
        return;
    }
    printf("Yes\n%lld",ans[1]);
    for(ll i=2;i<=n-m;i++) printf(" %lld",ans[i]);
    printf("\n");
}
void solve(){
    ll v1=0,v2=0;
    for(ll i=1;i<=n;i++) v1^=a[i];
    for(ll i=1;i<=m;i++) v2^=b[i];
    if(v1!=v2) printf("No\n");
    else{
        printf("Yes\n");
        if(n==m) printf("\n");
        else{
            printf("1");
            for(ll i=2;i<=n-m;i++) printf(" 1");
            printf("\n");
        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ll c,t; scanf("%lld %lld",&c,&t);
    for(ll i=1;i<=t;i++){
        input();
        if(n<=16&&m<=16&&t<=1000)
            solveBF();
        else
            solve();
    }
    return 0;
}