#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll N=1e5+10;
ll n,m;
vector<ll> e[N];
string b[N];
ll f[N],dep[N];
void dfsadd(ll x,ll fr,vector<string> &v){
    v.push_back(b[x]);
    for(ll &nxt:e[x]){
        if(nxt==fr) continue;
        dfsadd(nxt,x,v);
    }
}
void dfs(ll x,ll fr){
    f[x]=fr;
    dep[x]=dep[fr]+1;
    vector<string> v;
    for(ll &nxt:e[x]){
        if(nxt==fr) continue;
        dfs(nxt,x);
        dfsadd(nxt,x,v);
    }
    sort(v.begin(),v.end(),greater<string>());
    b[x]='1';
    for(string &s:v){
        b[x]+=s;
    }
    b[x]+='0';
}
void Main(){
    cin>>n;
    for(ll i=1;i<n;i++){
        ll u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    cin>>m;
    for(ll i=1;i<=m;i++){
        ll rt,t,ox,oy,r,ans=1;
        cin>>rt>>t>>ox>>oy>>r;
        dfs(rt,0);
        for(ll i=1;i<=n;i++){
            ans+=b[i]>b[t];
        }
        cout<<(ans<=r?1:0)<<'\n';
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin.tie(0); cout.tie(0); ios::sync_with_stdio(0);
    ll C,T=1;
    cin>>C;
    for(ll TT=1;TT<=T;TT++){
        Main();
    }
    return 0;
}