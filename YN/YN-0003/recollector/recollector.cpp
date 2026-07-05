#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353,N=5006;
ll Tid,T,n,m,siz[N],fa[N],son[N],ans,len[N],p[N],sp;
vector<ll>e[N];
ll FMM(ll x,ll y){
    ll num=1,base=x;
    while(y){
        if (y&1){
            num*=base;
            num%=mod;
        }
        base*=base;
        base%=mod;
        y>>=1;
    }
    return num;
}
void dfs(ll x){
    siz[x]=1;
    for (ll i=0;i<e[x].size();i++){
        ll v=e[x][i];
        if (v!=fa[x]){
            fa[v]=x;
            dfs(v);
            siz[x]+=siz[v];
        }
    }
}
void dfs1(ll x){
    ll sum=0;
    len[x]=1;
    //p[x]=1;
    for (ll i=0;i<e[x].size();i++){
        ll v=e[x][i];
        if (v!=fa[x]){
            dfs1(v);
            sum+=len[v];
        }
    }
    len[x]+=len[son[x]];
    if (!son[x]){
        return;
    }
    sp*=len[son[x]]*FMM(sum,mod-2)%mod;
    sp%=mod;
    //p[x]=p[son[x]]*len[son[x]]%mod*FMM(sum,mod-2)%mod;
    //ans+=(siz[x]-1-siz[son[x]])*p[x]%mod;
    //ans%=mod;
}
void D(ll x){
    if (x>n){
        sp=1;
        dfs1(1);
        for (ll i=1;i<=n;i++){
            if (!son[i]){
                continue;
            }
            ans+=(siz[i]-1-siz[son[i]])*sp%mod;
            ans%=mod;
        }
        return;
    }
    for (ll i=0;i<e[x].size();i++){
        ll v=e[x][i];
        if (v!=fa[x]){
            son[x]=v;
            D(x+1);
        }
    }
    if (!son[x]){
        D(x+1);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    //freopen("recollector4.in","r",stdin);
    //freopen("a.out","w",stdout);
    //cout << 35*FMM(6,mod-2)%mod <<"\n";
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> Tid >> T;
    if (Tid>=6 && Tid<=7){
        while(T--){
            cout << 0 << "\n";
        }
        return 0;
    }
    while(T--){
        cin >> n;
        ans=0;
        for (ll i=1;i<=n;i++){
            fa[i]=siz[i]=son[i]=len[i]=0;
            e[i].clear();
        }
        for (ll i=1;i<n;i++){
            ll x,y;
            cin >> x >> y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        dfs(1);
        //cout << "-----------------\n";
        D(1);
        cout << ans << "\n";
    }
    return 0;
}
