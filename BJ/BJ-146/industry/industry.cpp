#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll MAXN=1e5+15;
struct graph{
    ll nxt,to;
    graph(const ll &A=0,const ll &B=0):nxt(A),to(B){}
};
ll test,n,m,s,t,ox,oy,r,u,v,rt,tot,ans;
ll hd[MAXN],deg[MAXN],siz[MAXN],f[MAXN];
graph edge[MAXN<<1];
vector<ll> va,vb;
inline void add(const ll &u,const ll &v){
    edge[++tot]=graph(hd[u],v);
    deg[v]++;
    hd[u]=tot;
    return;
}
inline ll calc(const ll &s,const ll &t,const ll &r){
    if(s==t) return 1;
    if(s==rt||t==rt) return r>1;
    return r>2;
}
inline void dfs(const ll &u,const ll &fath){
    ll v;
    siz[u]=1,f[u]=0;
    for(ll i=hd[u];i;i=edge[i].nxt){
        v=edge[i].to;
        if(v!=fath){
            dfs(v,u);
            siz[u]+=siz[v];
            f[u]+=f[v]+siz[v];
        }
    }
    return;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>test>>n;
    for(ll i=1;i<n;i++){
        cin>>u>>v;
        add(u,v);
        add(v,u);
    }
    for(ll i=1;i<=n;i++) if(deg[v]>1) rt=i;
    cin>>m;
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        if(test==1){
            if(s==t){
                ans=1;
                cout<<ans<<'\n';
                continue;
            }
            ans=0;
            va.clear();
            vb.clear();
            if(ox==0) va.push_back(s);
            else if(s==rt||t==rt){
                va.push_back(s);
                va.push_back(t);
            }
            else{
                va.push_back(s);
                va.push_back(rt);
                va.push_back(t);
            }
            if(oy==0) vb.push_back(t);
            else if(s==rt||t==rt){
                vb.push_back(s);
                vb.push_back(t);
            }
            else{
                vb.push_back(s);
                vb.push_back(rt);
                vb.push_back(t);
            }
            for(auto &i:va) for(auto &j:vb) ans+=calc(i,j,r);
        }
        else{
            dfs(s,0);
            ans=1;
            for(ll i=1;i<=n;i++) ans+=f[i]>f[t];
            ans=ans<=r;
        }
        cout<<ans<<'\n';
    }
    return 0;
}
