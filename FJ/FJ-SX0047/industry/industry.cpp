#include<bits/stdc++.h>
#define LL long long
#define fr(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);
#define P pair<int,int>
#define fi first
#define se second
#define vec vector<int>
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
const int N=1e5+5,inf=1e9;
int id,n,m;
basic_string<int>E[N];
namespace sol1
{
    const int N=2005;
    int C[N][N];
    basic_string<int>e[N];
    void dfs(int x,int F){
        if(F){
            for(int &i:e[x]) if(i==F){
                swap(i,e[x].back()),e[x].pop_back();break;
            }
        }
        for(int i:e[x]) dfs(i,x);
    }
    vector<pair<int,int>>CL;
    inline int cmp(int x,int y){
        if(x==y||(!e[x].size()&&!e[y].size())) return 0;
        if(C[x][y]!=inf) return C[x][y];
        if(C[y][x]!=inf) return -C[y][x];
        if(!e[x].size()) return -1;
        if(!e[y].size()) return 1;
        CL.push_back({x,y});
        vector<int>A,B;
        for(int i:e[x]) A.push_back(i);
        for(int i:e[y]) B.push_back(i);
        sort(all(A),[](int x,int y){return cmp(x,y)==1;});
        sort(all(B),[](int x,int y){return cmp(x,y)==1;});
        int n=sz(A),m=sz(B);
        for(int i=0;i<min(n,m);i++){
            int v=cmp(A[i],B[i]);
            if(v==1) return C[x][y]=1;
            if(v==-1) return C[x][y]=-1;
        }
        if(n==m) return C[x][y]=0;
        return C[x][y]=n>m?1:-1;
    }
    inline void sol(){
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) C[i][j]=inf;
        for(int s,t,r;m--;){
            cin>>s>>t>>r>>r>>r;
            for(int i=1;i<=n;i++) e[i]=E[i];
            dfs(s,0);
            vector<int>g;
            for(int i=1;i<=n;i++) g.push_back(i);
            int rk=1;CL.clear();
            for(int i=1;i<=n;i++) rk+=cmp(i,t)==1;
            for(auto [u,v]:CL) C[u][v]=inf;
            cout<<(rk<=r)<<"\n";
        }
        
    }
}
namespace sol0
{
    int fa[N][19],d[N];
    void dfs(int x,int F){
        fa[x][0]=F;d[x]=d[F]+1;
        for(int i=1;i<=__lg(n);i++) fa[x][i]=fa[fa[x][i-1]][i-1];
        for(int y:E[x]) if(y^F) dfs(y,x);
    }
    inline int lca(int x,int y){
        if(d[x]<d[y]) swap(x,y);
        int t=d[x]-d[y];
        for(int i=0;t;t>>=1,i++) if(t&1) x=fa[x][i];
        if(x==y) return x;
        for(int i=__lg(n);~i;i--) if(fa[x][i]^fa[y][i]) x=fa[x][i],y=fa[y][i];
        return fa[x][0];
    }
    inline void sol()
    {
        dfs(1,0);
        for(int s,t,ox,oy,r;m--;){
            cin>>s>>t>>ox>>oy>>r;
            if(!ox&&!oy) cout<<(s==t)<<"\n";
            else if(!ox||!oy) cout<<"1\n";
            else cout<<d[s]+d[t]-2*d[lca(s,t)]+1<<"\n";
        }
    }
}
namespace sol_
{
    int rt;
    inline void sol(){
        for(int i=1;i<=n;i++) if(sz(E[i])==n-1){rt=i;break;}
        for(int s,t,ox,oy,r;m--;){
            cin>>s>>t>>ox>>oy>>r;
            vector<int>al,A,B;
            if(s==t) al={s};
            else{
                al={s,t};
                if(s!=rt&&t!=rt) al.push_back(rt);
            }
            if(!ox) A={s};
            else A=al;
            if(!oy) B={t};
            else B=al;
            int ans=0;
            for(int x:A) for(int y:B){
                int f;
                if(x==y) f=1;
                else if(x==rt) f=2;
                else f=(y==rt?2:3);
                ans+=(f<=r);
            }
            cout<<ans<<"\n";
        }
    }
}
int main()
{
    fr(industry)
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);cin>>id>>n;
    for(int i=1,u,v;i<n;i++) cin>>u>>v,E[u]+=v,E[v]+=u;cin>>m;
    if(id==2) return sol0::sol(),0;
    if(id==1) return sol_::sol(),0;
    if(3<=id&&id<=11) return sol1::sol(),0;
    return 0;
}