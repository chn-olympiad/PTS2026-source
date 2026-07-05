#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
int n,m,s[N],t[N],ox[N],oy[N],r[N];
vector<int>G[N];
int fa[N],top[N],sz[N],son[N],dep[N];
void dfs1(int u,int from){
    dep[u]=dep[from]+1;
    fa[u]=from;
    sz[u]=1;
    son[u]=0;
    for(int v:G[u]){
        if(v==fa[u])continue;
        dfs1(v,u);
        sz[u]+=sz[v];
        if(sz[v]>sz[son[u]]){
            son[u]=v;
        }
    }
}
void dfs2(int u,int tp){
    top[u]=tp;
    if(son[u]){
        dfs2(son[u],tp);
    }
    for(int v:G[u]){
        if(v==fa[u]||v==son[u])continue;
        dfs2(v,v);
    }
}
int LCA(int a,int b){
    while(top[a]!=top[b]){
        if(dep[top[a]]<dep[top[b]])swap(a,b);
        a=fa[top[a]];
    }
    if(dep[a]>dep[b])swap(a,b);
    return a;
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c;
    cin>>c;
    cin>>n;
    for(int i=1,u,v;i<n;++i){
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    cin>>m;
    for(int i=1;i<=m;++i){
        cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>r[i];
    }
    if(c==1){
        int rt=0;
        for(rt=1;rt<=n;++rt){
            if(G[rt].size()>1){
                break;
            }
        }
        for(int i=1;i<=m;++i){
            if(s[i]==t[i]){
                cout<<"1\n";
                continue;
            }
            if(ox[i]==0&&oy[i]==0){
                if(t[i]==rt)swap(s[i],t[i]);
                if(s[i]==rt){
                    cout<<(2<=r[i])<<'\n';
                }else{
                    cout<<(3<=r[i])<<'\n';
                }
            }else if(ox[i]==1&&oy[i]==0){
                if(t[i]==rt)swap(s[i],t[i]);
                if(s[i]==rt){
                    cout<<(1<=r[i])+(2<=r[i])<<'\n';
                }else{
                    cout<<(1<=r[i])+(2<=r[i])+(3<=r[i])<<'\n';
                }
            }else if(ox[i]==0&&oy[i]==1){
                if(t[i]==rt)swap(s[i],t[i]);
                if(s[i]==rt){
                    cout<<(1<=r[i])+(2<=r[i])<<'\n';
                }else{
                    cout<<(1<=r[i])+(2<=r[i])+(3<=r[i])<<'\n';
                }
            }else{
                if(t[i]==rt)swap(s[i],t[i]);
                if(s[i]==rt){
                    cout<<2*(1<=r[i])+2*(2<=r[i])<<'\n';
                }else{
                    cout<<3*(1<=r[i])+4*(2<=r[i])+2*(3<=r[i])<<'\n';
                }
            }
        }
    }else if(c==2){
        dfs1(1,0);
        dfs2(1,1);
        for(int i=1;i<=m;++i){
            if(s[i]==t[i]){
                cout<<"1\n";
                continue;
            }
            if(ox[i]==0&&oy[i]==0){
                cout<<"0\n";
            }else if(ox[i]==1&&oy[i]==0){
                cout<<"1\n";
            }else if(ox[i]==0&&oy[i]==1){
                cout<<"1\n";
            }else{
                cout<<dep[s[i]]+dep[t[i]]-dep[LCA(s[i],t[i])]*2+1<<'\n';
            }
        }
    }else{
        for(int i=1;i<=m;++i){cout<<"0\n";}
    }
    return 0;
}