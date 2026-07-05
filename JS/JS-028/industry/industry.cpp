#include<bits/stdc++.h>
#ifdef LOCAL
#define debug(...) fprintf(stderr,__VA_ARGS__)
#else
#define debug(...) __VA_ARGS__
#endif
#define rep(i,l,val) for(int i=(l);i<=(val);i++)
#define per(i,val,l) for(int i=(val);i>=(l);i--)
using namespace std;
int rd() {int x=0,f=1;char c=getchar();while(!isdigit(c))f=c=='-'?-1:f,c=getchar();while(isdigit(c))x=x*10+(c^48),c=getchar();return x*f;}
const int N=100005;
int tcid,n;
vector<int> G[N];
namespace flower {
    int f[2][2];
    void main() {
        f[1][1]=1,f[0][1]=2,f[1][0]=2,f[0][0]=3;
        int rt=1;
        rep(i,1,n) if(G[i].size()==n-1) rt=i;
        int m=rd();
        while(m--) {
            int s=rd(),t=rd(),ox=rd(),oy=rd(),val=rd();
            vector<int> X,Y;
            if(ox==0||s==t) X={s};
            else {
                if(s==rt&&t==rt) X={s};
                if(s==rt&&t!=rt) X={s,t};
                if(s!=rt&&t==rt) X={s,t};
                if(s!=rt&&t!=rt) X={s,rt,t};
            }
            if(oy==0||s==t) Y={t};
            else {
                if(s==rt&&t==rt) Y={s};
                if(s==rt&&t!=rt) Y={s,t};
                if(s!=rt&&t==rt) Y={s,t};
                if(s!=rt&&t!=rt) Y={s,rt,t};
            }
            int sum=0;
            for(int x:X) for(int y:Y) {
                if(x==y) sum++;
                else sum+=f[x==rt][y==rt]<=val;
            }
            printf("%d\n",sum);
        }
    }
}
namespace r1 {
    int fa[N][20],dep[N];
    void dfs(int u,int f) {dep[u]=dep[f]+1,fa[u][0]=f;for(int v:G[u]) if(v!=f) dfs(v,u);}
    int LCA(int u,int v) {
        if(dep[u]<dep[v]) swap(u,v);
        per(j,19,0) if(dep[fa[u][j]]>=dep[v]) u=fa[u][j];
        if(u==v) return u;
        per(j,19,0) if(fa[u][j]!=fa[v][j]) u=fa[u][j],v=fa[v][j];
        return fa[u][0];
    }
    int dis(int u,int v) {
        return dep[u]+dep[v]-dep[LCA(u,v)]*2+1;
    }
    void main() {
        dfs(1,0);
        rep(j,1,19) rep(u,1,n) fa[u][j]=fa[fa[u][j-1]][j-1];
        int m=rd();
        while(m--) {
            int s=rd(),t=rd(),ox=rd(),oy=rd(),val=rd();
            if(ox==0&&oy==0) printf("%d\n",s==t);
            if(ox==0&&oy==1) printf("%d\n",1);
            if(ox==1&&oy==0) printf("%d\n",1);
            if(ox==1&&oy==1) printf("%d\n",dis(s,t));
        }
    }
}
namespace n2 {
    #define int __int128
    const int N=2005,M=50;
    #define poly array<int,M>
    poly val[N];
    void operator+=(poly &p,poly q) {rep(i,0,M-1)p[i]+=q[i];}
    void mul(poly &p) {rep(i,1,M-1)p[i-1]+=p[i];}
    void dfs(int u,int f) {
        val[u].fill(0);
        for(int v:G[u]) if(v!=f) {
            dfs(v,u);
            val[u]+=val[v];
        }
        if(G[u].size()-(f!=0)) mul(val[u]);
        else val[u][M-2]=1;
    }
    int o[N],rnk[N][N];
    void main() {
        rep(i,1,n) o[i]=i;
        rep(x,1,n) {
            dfs(x,0);
            // debug("#####x=%d\n",x);
            // rep(y,1,n) {rep(i,0,9) debug("%d ",val[y][M-10+i]);debug("\n");}
            // if(x==1343) {rep(i,0,9) debug("%d ",val[706][M-10+i]);debug("\n");}
            sort(o+1,o+1+n,[](int i,int j){return val[i]>val[j];});
            int r=1;
            for(int i=1;i<=n;) {
                int j=i;
                for(;j<=n&&val[o[i]]==val[o[j]];j++) rnk[x][o[j]]=r;
                r+=j-i;
                // debug("[%d,%d)\n",i,j);
                i=j;
            }
        }
        // rep(x,1,n) {rep(i,1,n) debug("%d ",rnk[x][i]);debug("\n");}
        int m=rd();
        rep(i,1,m) {
            int s=rd(),t=rd(),ox=rd(),oy=rd(),val=rd();
            assert(ox==0&&oy==0);
            printf("%d\n",rnk[s][t]<=val);
        }
    }
    #undef int
}
// namespace realn2 {
//     const int N=2005;
//     int fa[N],dep[N];
//     vector<int> layer[N];
//     void dfs(int u,int f) {fa[u]=f,dep[u]=0;for(int v:G[u])if(v!=f)dfs(v,u),dep[u]=max(dep[u],dep[v]+1);layer[dep[u]].push_back(u);}
//     int o[N],rnk[N][N];
//     int x;
//     bool cmp(int u,int v) {
//         int t=min(G[u].size(),G[v].size());
//         rep(i,0,t-1) if(rnk[x][G[u][i]]!=rnk[x][G[v][i]]) return rnk[x][G[u][i]]<rnk[x][G[v][i]];
//         assert(G[u].size()==G[v].size());
//         return 0;
//     }
//     bool equal(int u,int v) {return u&&v&&!cmp(u,v)&&!cmp(v,u);}
//     void main() {
//         rep(i,1,n) o[i]=i;
//         for(x=1;x<=n;x++) {
//             dfs(x,0);
//             int tot=0;
//             rep(i,0,n) {
//                 // for(int u:layer[i]) sort(G[u].begin(),G[u].end(),[](int v,int w){return val[v]>val[w];});
//                 sort(layer[i].begin(),layer[i].end(),cmp);
//                 int cur=0;
//                 for(int u:layer[i]) {
//                     // if(equal(u,cur)) val[u]=tot;
//                 }
//             }
//         }
//         int m=rd();
//         rep(i,1,m) {
//             int s=rd(),t=rd(),ox=rd(),oy=rd(),val=rd();
//             assert(ox==0&&oy==0);
//             printf("%d\n",rnk[s][t]<=val);
//         }
//     }

// }
signed main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    tcid=rd(),n=rd();
    rep(i,2,n) {
        int u=rd(),v=rd();
        G[u].push_back(v);
        G[v].push_back(u);
    }
    if(tcid==1) flower::main();
    else if(tcid==2) r1::main();
    else n2::main();
    return 0;
}
//g++ -o industry industry.cpp -std=c++14 -O2 -Wall -fsanitize=address,undefined -DLOCAL
//for i in 8 9 11; do echo $i; ./industry < industry$i.in > industry$i.out; diff industry$i.out industry$i.ans -Z; done