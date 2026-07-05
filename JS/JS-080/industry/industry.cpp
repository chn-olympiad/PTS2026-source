#include<bits/stdc++.h>
using namespace std;
#define N 200005
int c,n;
namespace c2{
#define K 20
int dep[N],fa[N][K];
vector<int> E[N];
void dfs(int u,int f){
    dep[u]=dep[f]+1,fa[u][0]=f;
    for(int i=1;i<K;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
    for(int it:E[u])
        if(it^f)
            dfs(it,u);
}
int kfa(int u,int k){
    for(int i=0;i<K;i++)
        if(k&(1<<i))
            u=fa[u][i];
    return u;
}
int lca(int u,int v){
    if(dep[u]<dep[v])swap(u,v);
    u=kfa(u,dep[u]-dep[v]);
    if(u==v)return u;
    for(int i=19;~i;i--)
        if(fa[u][i]^fa[v][i])
            u=fa[u][i],v=fa[v][i];
    return fa[u][0];
}
void solve(){
    for(int i=1,l,r;i<n;i++)cin>>l>>r,E[l].push_back(r),E[r].push_back(l);
    dfs(1,0);
    int q;
    cin>>q;
    while(q--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(r==1){
            if(ox+oy==1){
                cout<<"1\n";
                continue;
            }
            if(ox+oy==2){
                int l=lca(s,t);
                cout<<dep[s]+dep[t]-2*dep[l]+1<<'\n';
                continue;
            }
            cout<<(s==t)<<'\n';
        }else cout<<'\n';
    }
}
}
namespace c1{
    int deg[N],rt;
    vector<int> rte(int l,int r){
        vector<int> v;
        if(l==r){
            v.push_back(l);
            return v;
        }
        v.push_back(l),v.push_back(r);
        if(l!=rt&&r!=rt)v.push_back(rt);
        return v;
    }
    int rnk(int x,int y){
        if(x==y)return 1;
        if(x==rt)return 2;
        if(y==rt)return 2;
        return 3;
    }
    void solve(){
        for(int i=1,l,r;i<n;i++)cin>>l>>r,deg[l]++,deg[r]++;
        for(int i=1;i<=n;i++)
            if(deg[i]==n-1){
                rt=i;
                break;
            }
            int q;
            cin>>q;
        while(q--){
            int s,t,ox,oy,r,ans=0;
            cin>>s>>t>>ox>>oy>>r;
            vector<int> vl,vr;
            if(ox)vl=rte(s,t);
            else vl.push_back(s);
            if(oy)vr=rte(s,t);
            else vr.push_back(t);
            for(int it:vl)for(int jt:vr)ans+=(rnk(it,jt)<=r);
            cout<<ans<<'\n';
        }
    }
}
main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
    cin>>c>>n;
    if(c==2){
        c2::solve();
        return 0;
    }
    if(c==1){
        c1::solve();
        return 0;
    }
}