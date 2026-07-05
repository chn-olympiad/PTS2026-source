#include<bits/stdc++.h>
using namespace std;
#define F(i,k,n) for (int i=k;i<=n;i++)
#define R(i,k,n) for (int i=k;i>=n;i--)
#define mpr make_pair
#define db long double
#define ins insert
#define pu push_back
#define mes(a,b) memset(a,b,sizeof a)
const int N=2e5+10;
const int M=29;
const int mod=998244353;
const db eps=1e-9;
//2026 联合省选 JXOI RP++!!!
//GIVE ME E!!!
//N50921913
int n,m,s,t,ox,oy,r,a,b,rt;
int deg[N];
vector<int>T[N];
int fa[N];
bool p[N];
int c;
int dep[N];
int pp[N][M];
void dfs2(int u,int p){
    pp[u][0]=p;
    F(i,1,20) pp[u][i]=pp[pp[u][i-1]][i-1];
    dep[u]=dep[p]+1;
    F(i,0,(int)T[u].size()-1){
        int v=T[u][i];
        if (v==p) continue;
        dfs2(v,u);
    }
}
int LCA2(int x,int y){
    if (x==y) return x;
    if (dep[x]<dep[y]) swap(x,y);
    int delta=dep[x]-dep[y];
    F(i,20,0){
        if (delta>=(1<<i)){
            x=pp[x][i];
            delta-=(1<<i);
        }
    }
    if (x==y) return x;
    R(i,20,0){
        if (pp[x][i]!=pp[y][i]){
            x=pp[x][i];
            y=pp[y][i];
        }
    }
    return pp[x][0];
}
void dfs(int u,int p){
    fa[u]=p;
    F(i,0,(int)T[u].size()-1){
        int v=T[u][i];
        if (v==p) continue;
        dfs(v,u);
    }
}
int LCA(int x,int y){
    int qp=x,ans=y;
    while (x) p[x]=1,x=fa[x];
    while (!p[y]){
        y=fa[y];
    }
    ans=y;
    while (qp) p[qp]=0,qp=fa[qp];
    return ans;
}
vector<int> get(int u,int v){
    vector<int>qp;
    int lca=LCA(u,v);
    while (u!=lca) qp.pu(u),u=fa[u];
    while (v!=lca) qp.pu(v),v=fa[v];
    qp.pu(lca);
    return qp; 
}
int gg(int u,int v){
    if (u==v) return 1;
    if (u==rt && v!=rt) return 2;
    if (u==rt && v==rt) return 1;
    if (u!=rt && v==rt) return 2;
    if (u!=rt && v!=rt) return 3;
    return 0;
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>c>>n;
    if (c==1){
        F(i,1,n-1){
            cin>>a>>b;
            deg[a]++;
            deg[b]++;
            T[a].pu(b);
            T[b].pu(a);
        }
        F(i,1,n){
            if (deg[i]>=n-1){
                rt=i;
                break;
            }
        }
        dfs(rt,0);
        cin>>m;
        while (m--){
            cin>>s>>t>>ox>>oy>>r;
            vector<int>S,T;
            if (ox==0) S=get(s,s);
            else S=get(s,t);
            if (oy==0) T=get(t,t);
            else T=get(s,t);
            int cnt=0;
            F(i,0,(int)S.size()-1){
                F(j,0,(int)T.size()-1){
                    int u=S[i],v=T[j];
                    cnt+=(gg(u,v)<=r);
                }
            }
            cout<<cnt<<'\n';
        }
    }
    else{
        F(i,1,n-1){
            cin>>a>>b;
            T[a].pu(b);
            T[b].pu(a);
        }
        dfs2(1,0);
        cin>>m;
        while (m--){
            cin>>s>>t>>ox>>oy>>r;
            if (ox && oy){
                cout<<dep[s]+dep[t]-2*dep[LCA2(s,t)]+1<<'\n';
            }
            else if (ox || oy) cout<<1<<'\n';
            else cout<<(s==t)<<'\n';
        }
    }
    return 0;
}
