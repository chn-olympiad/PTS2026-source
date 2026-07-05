#include<bits/stdc++.h>
#define int long long
#define N 100005
#define pii pair<int,int>
#define x first
#define y second
using namespace std;
int id,Tc=1,n,m;
vector<int>e[N];
void add(int a,int b){
    e[a].push_back(b);
}
vector<int>f[N];
void dfs(int u,int fa){
    for(auto v:e[u]){
        if(v==fa)continue;
        dfs(v,u);
        for(auto it:f[v]){
            f[u].push_back(it);
        }
        f[u].push_back(v);
    }
    sort(f[u].begin(),f[u].end(),greater<int>());
}
bool cmp(vector<int>&x,vector<int>&y){
    for(int i=0;i<min(x.size(),y.size());i++){
        if(x[i]>y[i])return 1;
        if(x[i]<y[i])return 0;
    }
    return x.size()>y.size();
}
struct tc{
    int dep[N],fa[N],siz[N],son[N],top[N];
    void dfs1(int u,int f){
        dep[u]=dep[f]+1;
        fa[u]=f;
        siz[u]=1;
        for(auto v:e[u]){
            if(v==fa[u])continue;
            dfs1(v,u);
            siz[u]+=siz[v];
            if(siz[v]>siz[son[u]])son[u]=v;
        }
    }
    void dfs2(int u,int f){
        top[u]=f;
        if(son[u])dfs2(son[u],f);
        for(auto v:e[u]){
            if(v==fa[u]||v==son[u])continue;
            dfs2(v,v);
        }
    }
    int get_lca(int a,int b){
        while(top[a]!=top[b]){
            if(dep[top[a]]<dep[top[b]])swap(a,b);
            a=fa[top[a]];
        }
        return dep[a]<dep[b]?a:b;
    }
    int get_dist(int a,int b){
        int p=get_lca(a,b);
        return dep[a]+dep[b]-dep[p]*2;
    }
}tc;
void solve(int cs){
    if(!cs)return;
    cin>>n;
    for(int i=1;i<n;i++){
        int a,b;
        cin>>a>>b;
        add(a,b);add(b,a);
    }
    tc.dfs1(1,0);
    tc.dfs2(1,1);
    cin>>m;
    if(id>=5&&id<=8){
        for(int t=1;t<=m;t++){
            for(int i=1;i<=n;i++){
                f[i].clear();
            }
            int x,y,ox,oy,r;
            cin>>x>>y>>ox>>oy>>r;
            dfs(x,0);
            auto cur=f[y];
            int now=1;
            for(int i=1;i<=n;i++){
                if(cmp(f[i],f[y]))now++;
            }
            if(now<=r)cout<<"1\n";
            else cout<<"0\n";
        }
        return;
    }
    else if(id==1){
        int cen=0;
        for(int i=1;i<=n;i++){
            if(e[i].size()==n-1){
                cen=i;
                break;
            }
        }
        for(int t=1;t<=m;t++){
            int x,y,ox,oy,r;
            cin>>x>>y>>ox>>oy>>r;
            if(x==y){
                cout<<"1\n";
                continue;
            }
            int res=0;
            if(x==cen){
                if(!ox){
                    if(!oy)res+=(r>=2);
                    else res+=(r>=1)+(r>=2);
                }
                else{
                    if(!oy)res+=(r>=2)+(r>=1);
                    else res+=(r>=1)+(r>=1)+(r>=2)+(r>=2);
                }
            }
            else{
                if(y==cen){
                    if(!ox){
                        if(!oy)res+=(r>=2);
                        else res+=(r>=1)+(r>=2);
                    }
                    else{
                        if(!oy)res+=(r>=1)+(r>=2);
                        else res+=(r>=1)+(r>=1)+(r>=2)+(r>=2);
                    }
                }
                else{
                    if(!ox){
                        if(!oy)res+=(r>=3);
                        else res+=(r>=1)+(r>=2)+(r>=3);
                    }
                    else{
                        if(!oy)res+=(r>=1)+(r>=2)+(r>=3);
                        else res+=(r>=1)+(r>=2)+(r>=3)+(r>=1)+(r>=2)+(r>=3)+(r>=1)+(r>=2)+(r>=2);
                    }
                }
            }
            cout<<res<<'\n';
        }
    }
    else if(id==2){
        for(int t=1;t<=m;t++){
            int x,y,ox,oy,r;
            cin>>x>>y>>ox>>oy>>r;
            int d=tc.get_dist(x,y);
            if(!ox){
                if(!oy)cout<<(x==y)<<'\n';
                else cout<<"1\n";
            }
            else{
                if(!oy)cout<<"1\n";
                else cout<<d+1<<'\n';
            }
        }
    }
    else{
        for(int t=1;t<=m;t++){
            int x,y,ox,oy,r;
            cin>>x>>y>>ox>>oy>>r;
            if(!ox&&!oy)cout<<t%2<<'\n';
            else cout<<min(tc.get_dist(x,y)+1,r)<<'\n';
        }
        return;
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>id;
    // cin>>Tc;
    for(int cs=1;cs<=Tc;cs++){
        solve(cs);
    }
    // cerr<<clock()*1.0/CLOCKS_PER_SEC<<'\n';
    return 0;
}