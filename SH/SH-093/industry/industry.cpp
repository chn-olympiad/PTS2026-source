#include<bits/stdc++.h>
#define N 100002
#define LOGN 20
using namespace std;
typedef long long ll;
ll c,n,m,s,t,r,cnt[N],X,in[N],out[N],timer,d[N],p[N][LOGN],logn;
bool ox,oy;
vector<ll> to[N];
void dfs(ll u,ll fa){
    in[u]=++timer;
    d[u]=d[fa]+1;
    p[u][0]=fa;
    for(ll i=1;i<=logn;++i)p[u][i]=p[p[u][i-1]][i-1];
    for(ll i=0;i<to[u].size();++i){
        ll v=to[u][i];
        if(v==fa)continue;
        dfs(v,u);
    }
    out[u]=++timer;
}
bool up(ll u,ll v){
    return !u||in[u]<=in[v]&&out[u]>=out[v];
}
ll lca(ll u,ll v){
    if(up(u,v))return u;
    if(up(v,u))return v;
    if(d[u]<d[v])swap(u,v);
    for(ll i=logn;i>=0;--i)
        if(up(v,p[u][i]))u=p[u][i];
    if(d[u]>d[v])u=p[u][0];
    for(ll i=logn;i>=0;--i)
        if(p[u][i]!=p[v][i]){
            u=p[u][i];
            v=p[v][i];
        }
    return p[u][0];
}
ll len(ll u,ll v){
    if(up(u,v))return d[v]-d[u]+1;
    if(up(v,u))return d[u]-d[v]+1;
    ll dlca=d[lca(u,v)];
    return d[u]+d[v]-2*dlca+1;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    logn=log2(n)+1;
    for(ll i=1;i<n;++i){
        ll u,v;
        cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
        ++cnt[u];
        ++cnt[v];
        if(cnt[u]>1)X=u;
        if(cnt[v]>1)X=v;
    }
    dfs(1,0);
    cin>>m;
    for(ll i=1;i<=m;++i){
        cin>>s>>t>>ox>>oy>>r;
        if(s==t)cout<<"1\n";
        else if(c==1){
            if(s==X||t==X){
                if(!ox&&!oy){
                    if(r>1)cout<<"1\n";
                    else cout<<"0\n";
                }else if(!ox||!oy){
                    if(r>1)cout<<"2\n";
                    else cout<<"1\n";
                }else{
                    if(r>1)cout<<"4\n";
                    else cout<<"2\n";
                }
            }else{
                if(!ox&&!oy){
                    if(r>2)cout<<"1\n";
                    else cout<<"0\n";
                }else if(!ox||!oy){
                    if(r>2)cout<<"3\n";
                    else if(r==2)cout<<"2\n";
                    else cout<<"1\n";
                }else{
                    if(r>2)cout<<"9\n";
                    else if(r==2)cout<<"7\n";
                    else cout<<"3\n";
                }
            }
        }else{
            if(!ox&&!oy)cout<<"0\n";
            else if(!ox||!oy)cout<<"1\n";
            else cout<<len(s,t)<<'\n';
        }
    }
    return 0;
}
