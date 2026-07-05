#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;

namespace Rewrite{
    int f[2005][2005],n,fa[200005][20];
    vector<int>ed[200005],son[200005];
    int cmp(int x,int y){
        if(son[x].size()==0&&son[y].size()==0)return -1;
        int res=-1;int i=0;
        for(;i<son[x].size()&&i<son[y].size();i++){
            int rs=cmp(son[x][i],son[y][i]);
            if(rs!=-1){
                return rs;
            }
        }
        if(i<son[x].size())return 1;
        if(i<son[y].size())return 0;
        return -1;
    }
    void makeroot(int x,int f){
        for(auto v:ed[x]){
            if(v==f)continue;
            makeroot(v,x);
            son[x].push_back(v);
        }
        for(int i=0;i<son[x].size();i++){
            for(int j=i+1;j<son[x].size();j++){
                if(cmp(son[x][i],son[x][j])==0){
                    swap(son[x][i],son[x][j]);
                }
            }
        }
    }
    int dep[200005];
    void init_tree(int x,int f){
        dep[x]=dep[f]+1;
        for(auto v:ed[x]){
            if(v==f)continue;
            init_tree(v,x);
        }
        fa[x][0]=f;
    }
    int calc(int x,int y){// calculate f
        int res=1;
        for(int j=1;j<=n;j++){
            son[j].clear();
        }
        makeroot(x,x);
        for(int i=1;i<=n;i++){
            res+=max(cmp(i,y),0);
        }
        return res;
    }
    int LCA(int u,int v){
        if(dep[v]>dep[u])swap(u,v);
        for(int i=19;i>=0;i--){
            if(dep[fa[u][i]]>=dep[v]){
                u=fa[u][i];
            }
        }
        for(int i=19;i>=0;i--){
            if(fa[u][i]!=fa[v][i]){
                u=fa[u][i];
                v=fa[v][i];
            }
        }
        if(u!=v)u=fa[u][0];
        return u;
    }
    void Nakatsu_Shizuru(int C){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            ed[u].push_back(v);
            ed[v].push_back(u);
        }
        if(C==2){
            init_tree(1,1);
            for(int i=1;i<20;i++){
                for(int j=1;j<=n;j++){
                    fa[j][i]=fa[fa[j][i-1]][i-1];
                }
            }
            int Q;cin>>Q;
            while(Q--){
                int s,t,ox,oy,r;
                cin>>s>>t>>ox>>oy>>r;
                if(ox==1&&oy==1){
                    int lca=LCA(s,t);
                    cout<<dep[s]+dep[t]-2*dep[lca]+1<<endl;
                }
                else if(ox==1||oy==1){
                    cout<<1<<endl;
                }
                else{
                    cout<<(int)(s==t)<<endl;
                }
            }

            return;
        }
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                f[i][j]=calc(i,j);
            }
        }
        int Q;cin>>Q;
        while(Q--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            cout<<(int)(f[s][t]<=r)<<endl;
        }
        return;
    }
}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T=1,C;
    cin>>C;
    // cin>>T;
    while(T--){
        Rewrite::Nakatsu_Shizuru(C);
    }
    return 0;
}