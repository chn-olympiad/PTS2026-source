#include<bits/stdc++.h>
using namespace std;
const int N=1e5+25;
int c,T,n,m,fa[N][18],dep[N],a[2005][2005];
vector<int> g[N];
inline int read(){
    int x=0;
    char c=getchar();
    while(c<'0'||c>'9'){
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        x=(x<<1)+(x<<3)+(c^48);
        c=getchar();
    }
    return x;
}
void dfs1(int u,int p){
    fa[u][0]=p;
    dep[u]=dep[p]+1;
    for(int i=1;i<=17;i++){
        fa[u][i]=fa[fa[u][i-1]][i-1];
        if(!fa[u][i]) break;
    }
    for(int v:g[u]){
        if(v==fa[u][0]) continue;
        dfs1(v,u);
    }
}
int getlca(int u,int v){
    if(dep[u]<dep[v]) swap(u,v);
    for(int i=17;i>=0;i--){
        int fu=fa[u][i];
        if(dep[fu]>=dep[v]){
            u=fu;
        }
    }
    if(u==v){
        return u;
    }
    for(int i=17;i>=0;i--){
        int fu=fa[u][i],fv=fa[v][i];
        if(fu!=fv) u=fu,v=fv;
    }
    return fa[u][0];
}
void getpath(vector<int> &a,int u,int v,int lca){
    while(u!=lca){
        a.push_back(u);
        u=fa[u][0];
    }
    while(v!=lca){
        a.push_back(v);
        v=fa[v][0];
    }
    a.push_back(lca);
    return;
}
void solve1(){
    int rt=0;
    for(int i=1;i<=n;i++){
        if((int)g[i].size()==n-1){
            rt=i;
            break;
        }
    }
    m=read();
    while(m--){
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        int lca=getlca(s,t);
        vector<int> v1,v2;
        if(ox==0) v1.push_back(s);
        else getpath(v1,s,t,lca);
        if(oy==0) v2.push_back(t);
        else getpath(v2,s,t,lca);
        int ans=0;
        if(r>=3){
            cout<<(int)v1.size()*v2.size()<<"\n";
            continue;
        }
        for(int x:v1){
            for(int y:v2){
                int rk;
                if(x==y) rk=1;
                else if(x==rt||y==rt) rk=2;
                else rk=3;
                if(rk<=r) ans++;
            }
        }
        cout<<ans<<"\n";
    }
}
void solve2(){
    m=read();
    while(m--){
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        if(ox==0&&oy==0){
            cout<<(s==t?1:0)<<"\n";
        }else if(ox==1&&oy==1){
            int lca=getlca(s,t);
            cout<<dep[s]+dep[t]-2*dep[lca]+1<<"\n";
        }else cout<<"1\n";
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read(),n=read();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        g[u].push_back(v),g[v].push_back(u);
    }
    dfs1(1,0);
    if(c==1) solve1();
    else if(c==2) solve2();
    return 0;
}
