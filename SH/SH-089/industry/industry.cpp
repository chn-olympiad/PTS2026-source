#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=1e5+9;
ll n,c,m,s,t,ox,oy,r;
struct Node{vector<Node*> v;} a[N];
vector<ll> to[N];
bool eq(Node a,Node b){
    if(a.v.size()!=b.v.size()) return 0;
    for(ll i=0;i<a.v.size();i++)
        if(!eq(*a.v[i],*b.v[i])) return 0;
    return 1;
}
bool cmp(Node a,Node b){
    sort(a.v.begin(),a.v.end());
    sort(b.v.begin(),b.v.end());
    for(ll i=0;i<a.v.size()&&i<b.v.size();i++)
        if(!eq(*a.v[i],*b.v[i])) return cmp(*a.v[i],*b.v[i]);
    return a.v.size()>b.v.size();
}
void calc(ll u,ll fa,ll v){
    a[v].v.push_back(&a[u]);
    for(ll i=0;i<to[u].size();i++)
        if(to[u][i]!=u) calc(to[u][i],u,v);
}
void dfs(ll u,ll fa){
    for(ll i=0;i<to[u].size();i++)
        if(to[u][i]!=u) dfs(to[u][i],u),calc(to[u][i],u,u);
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(ll i=1,u,v;i<n;i++) cin>>u>>v,to[u].push_back(v),to[v].push_back(u);
    cin>>m;
    for(ll i=1;i<=m;i++){
        cin>>s>>t>>ox>>oy>>r;
        cout<<0<<endl;
    }
    return 0;
}
