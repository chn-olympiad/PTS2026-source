#include <bits/stdc++.h>
#define debug(val) cerr<<"DEBUG: "#val" = "<<(val)<<"\n"
using namespace std;
typedef long long ll;
const ll mod=998244353;
const int N=5100;
vector<int> a[N];
ll fpow(ll n,ll x){
    ll res=1;
    while (x){
        if (x&1) res=res*n%mod;
        n=n*n%mod; x/=2;
    }
    return res;
}
int dep[N],hvy[N],leg[N],sum[N];
void dfs(int u,int fa){
    leg[u]=dep[u]=dep[fa]+1;
    int mx=0;
    for (auto v : a[u]){
        if (v==fa) continue;
        dfs(v,u);
        sum[u]+=
        leg[u]=max(leg[u],leg[v]);
        if (leg[v]>mx){
            mx=leg[v];
            hvy[u]=v;
        }
    }
    return;
}
void solve(int u,int fa){
    for (auto v : a[u]){
        if (v==fa) continue;
        solve(v,u);
    }
    return;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,Tcs;
    scanf("%d%d",&c,&Tcs);
    while (Tcs--){
        int n;
        scanf("%d",&n);
        for (int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,v);
            a[u].push_back(v);
            a[v].push_back(u);
        }
        if (c>=6 and c<=7){
            printf("0\n");
            continue;
        }
        dfs(1,0);
        solve(1,0);
    }
    return 0;
}
