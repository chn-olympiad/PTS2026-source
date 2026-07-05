#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define pb push_back
const ll N=1e5+10;
ll c,n,x,y,m,s,t,ox,oy,r,sz[N],f[N][22],d[N],tmp;
vector<ll> e[N];
void dfs(ll x,ll fa){
    f[x][0]=fa;d[x]=d[fa]+1;
    for(int i=1;i<=20;i++) f[x][i]=f[f[x][i-1]][i-1];
    for(auto y:e[x])
        if(y!=fa) dfs(y,x);
}
ll lca(ll x,ll y){
    if(d[x]<d[y]) swap(x,y);
    for(int i=20;~i;i--)
        if(d[f[x][i]]>=d[y]) x=f[x][i];
    if(x==y) return x;
    for(int i=20;~i;i--)
        if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
    return f[x][0];
}
ll calc(bool p,ll x,ll y){
    if(p) return d[x]+d[y]-d[lca(x,y)]*2+1;
    return 1;
}
bool In(bool p,ll x,ll y){
    if(p) return 1;
    return x==tmp;
}
bool In2(bool p,ll x,ll y){
    if(p) return 1;
    return y==tmp;
}
bool cmp(ll x,ll y){return sz[x]>sz[y];}
ll F(ll x,ll y){
    ll tot=1;
    for(int i=1;i<=n;i++)
        if(cmp(i,y)) tot++;
    return tot;
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++) cin>>x>>y,e[x].pb(y),e[y].pb(x);
    if(c==1) for(int i=1;i<=n;i++) if(e[i].size()>e[tmp].size()) tmp=i;
    cin>>m;dfs(1,0);
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        if(c==1){
            ll ans=0;
            if(r==1){
                ans=calc(ox&oy,s,t);
                if(!ox&&!oy&&s!=t) ans=0;
            }else if(r==2){
                if(s==t) ans=1;
                else if(s==tmp){
                    if(!ox&&!oy) ans=1;
                    else if(!ox) ans=calc(oy,s,t);
                    else if(!oy) ans=2;
                    else ans=calc(ox,s,t)+calc(oy,s,t);
                }else if(t==tmp){
                    if(!ox&&!oy) ans=1;
                    else if(!oy) ans=calc(ox,s,t);
                    else if(!ox) ans=2;
                    else ans=calc(ox,s,t)+calc(oy,s,t);
                }
                else if(!In(ox,s,t)&&!In2(oy,s,t)) ans=(s==t);
                else if(!In(ox,s,t)) ans=calc(ox,s,t)+1;
                else if(!In2(oy,s,t)) ans=calc(oy,s,t)+1;
                else if(!ox&&!oy) ans=1;
                else if(!ox) ans=calc(oy,s,t);
                else if(!oy) ans=calc(ox,s,t);
                else ans=calc(ox,s,t)+(calc(ox,s,t)-1)*2;
            }else ans=calc(ox,s,t)*calc(oy,s,t);
            cout<<ans<<"\n";
        }else if(c==2){
            ll ans=0;
            if(!ox&&!oy) ans=(s==t);
            else if(!ox||!oy) ans=1;
            else ans=calc(1,s,t);
            cout<<ans<<"\n";
        }
    }
    return 0;
}
/*
g++ industry.cpp -o t -std=c++14 -O2
*/