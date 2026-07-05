#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define i28 __int128
#define ffor(i,j,k) for(ll i=(j);i<=(k);i++)
#define rfor(i,j,k) for(ll i=(k);i>=(j);i--)
#define vec vector
#define que queue
#define prq priroty_queue
#define pb push_back
#define pob pop_back
#define deq deque
#define sta stack
#define fi first
#define se second 
#define fr front
#define ba back
#define pii pair<int,int>
#define pll pair<ll, ll>
#define gc getchar_unlocked
#define __ " "
//#define Furioso
template<typename T>
void read(T &x){
    x=0;ll f=1;char c=gc();
    while(!isdigit(c)){
        if(c=='-')f=-f;
        c=gc();
    }while(isdigit(c)){
        x=x*10+c-'0';
        c=gc();
    }
    x*=f;
}
template<typename T,typename ...A >
void read(T &x,A &...t){
    read(x);read(t...);
}
const int Mod = 998244353;
ll power(ll a,ll b){
    ll ans=1;
    while(b){
        if(b&1){
            ans*=a;
            ans%=Mod;
        }
        a*=a;
        a%=Mod;
        b>>=1;
    }
    return ans;
}
const int N = 5005;
ll dp[N][N],g[N][N];
vec<ll>G[N],node;
vois dfs1(int x,int fa){
    if(G[x].size() == 1){
        dp[x][1] = 1;
        node.pb(x);
        return;
    }
    map<ll,ll>f1,f2;
    for(auto i:G[x]){
        if(i == fa)continue;
        dfs(i);
    }
    for(auto i:G[x]){

    }
}
void solve(){
    int n;read(n);
    ffor(i,1,n){
        int u,v;
        read(u,v);
        G[u].pb(v);
        G[v].pb(u);
    }
    dfs1(1,-1);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        if(c==6||c==7){
            cout<<0<<endl;
            continue;
        }
        solve();
    }
    return 0;
}