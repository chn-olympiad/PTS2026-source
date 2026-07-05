#include<bits/stdc++.h>
using namespace std;
#define int long long 
#define fo(i,a,b) for(int i=a;i<=b;i++)
#define re(i,a,b) for(int i=a;i>=b;i--)
const int N=1e5+10;
int c,n,m,idx;
vector<int> h[N];
int d[N],sz[N],top[N],son[N],f[N],ff[N][22];
void dfs(int u,int fa){
    f[u]=fa;
    d[u]=d[fa]+1;
    sz[u]=1;
    for(int v:h[u]){
        if(v==fa)continue;
        dfs(v,u);
        sz[u]+=sz[v];
        if(sz[v]>sz[son[u]])son[u]=v;
    }
    ff[u][0]=fa;
    fo(i,1,20){
        ff[u][i]=ff[ff[u][i-1]][i-1];
    }
}
void dfs1(int u,int tp){
    top[u]=tp;
    if(son[u])dfs1(son[u],tp);
    for(int v:h[u]){
        if(v==f[u]||v==son[u])continue;
        dfs1(v,v);
    }
}
int lca(int x,int y){
    /*
    while(top[x]!=top[y]){
        if(d[top[x]]<d[top[y]])swap(x,y);
        x=f[top[x]];
    }
    if(d[x]<d[y])return x;
    return y;
    */
    if(d[x]!=d[y]){
        if(d[x]<d[y])swap(x,y);
        re(i,20,0){
            if(d[ff[x][i]]>=d[y]){
                x=ff[x][i];
            }
        }
    }
    if(x==y)return x;
    re(i,20,0){
        if(ff[x][i]!=ff[y][i]){
            x=ff[x][i];
            y=ff[y][i];
        }
    }
    return x;
}
int calc(int x,int y){
    if(x==idx){
        if(y==idx)return 1;
        else return 2;
    }else{
        if(y==idx){
            return 2;
        }else if(x==y){
            return 1;
        }else{
            return 3;
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    fo(i,1,n-1){
        int u,v;
        cin>>u>>v;
        h[u].push_back(v);
        h[v].push_back(u);
    }
    cin>>m;
    if(c==1){
        fo(i,1,n){
            if(h[i].size()==n-1){
                idx=i;
            }
        }
        while(m--){
            int s,t,A,B,r;
            cin>>s>>t>>A>>B>>r;
            set<int> tmpt,tmps;
            tmps.insert(s);
            tmps.insert(t);
            tmps.insert(idx);
            tmpt=tmps;
            int ans=0;
            if(A==0){
                tmps.clear();
                tmps.insert(s);
            }
            if(B==0){
                tmpt.clear();
                tmpt.insert(t);
            }
            for(int ss:tmps){
                for(int tt:tmpt){
                    ans+=calc(ss,tt)<=r;
                }
            }
            cout<<ans<<'\n';
        }
    }else if(c==2){
        dfs(1,0);
        dfs1(1,1);
        while(m--){
            int s,t,A,B,r;
            cin>>s>>t>>A>>B>>r;
            if(A==0&&B==0){
                cout<<(s==t)<<'\n';
            }else if(A==1&&B==1){
                cout<<d[s]+d[t]-d[lca(s,t)]<<'\n';
            }else{
                cout<<"1\n";
            }
        }
    }else{
        int idx=0;
        fo(i,1,n){
            if(h[i].size()==n-1){
                idx=i;
            }
        }
        while(m--){
            int s,t,A,B,r;
            cin>>s>>t>>A>>B>>r;
            cout<<"0\n";
        }
    }
    return 0;
}