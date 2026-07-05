#include "starmap.h"
#include<bits/stdc++.h>

int cid;
void init(int c, int t) {
    cid=c;
    return;
}
const int Maxn=505;
std::vector<int> G[Maxn];
int N,M,K,P;
namespace sub1{
    bool vis[Maxn];
    void work(){
        report(N*(N-1)/2);
        for(int i=1;i<=N;++i){
            for(int j=1;j<=N;++j) vis[j]=0;
            for(int v:G[i]) vis[v]=1;
            for(int j=i+1;j<=N;++j) if (!vis[j]){
                std::vector<int> tmp;
                tmp.push_back(i);tmp.push_back(j);
                invert(tmp);
            }
        }
    }
}
namespace sub2{
    int vis[Maxn][Maxn];
    void oper(int a,int b,int c){
        vis[a][b]^=1;vis[b][c]^=1;vis[a][c]^=1;
        vis[b][a]^=1;vis[c][b]^=1;vis[c][a]^=1;
        std::vector<int> tmp;tmp.push_back(a);
        tmp.push_back(b);tmp.push_back(c);invert(tmp);
    }
    void work(){
        for(int i=1;i<=N;++i) for(int j=1;j<=N;++j) vis[i][j]=(i!=j);
        for(int i=1;i<=N;++i) for(int v:G[i]) vis[i][v]=0;
        int res=0;
        for(int i=1;i<=N;++i){
            int v=N-1-G[i].size();
            if (v&1) ++res;
        }
        report(N*(N-1)/2-res/2);
        for(int i=1;i<=N;++i){
            int lst=-1;
            for(int j=1;j<=N;++j) if (i!=j&&vis[i][j]){
                if (lst==-1) lst=j;
                else{oper(i,j,lst);lst=-1;}
            }
        }
        int cnt=0;
        for(int i=1;i<=N;++i) for(int j=1;j<=N;++j) if (!vis[i][j]&&i!=j) ++cnt;
    }
}
namespace sub3{
    const int Maxn=50005;
    int adj[20][20],p[Maxn],tot,np[20],id,ansid;
    std::mt19937 rng(time(nullptr));
    std::vector<int> ans[Maxn],now[Maxn];
    int calc(int S){
        int ct=0,res=0;
        for(int i=0;i<N;++i) if (S&(1<<i)) np[++ct]=i+1;
        for(int i=1;i<=ct;++i) for(int j=i+1;j<=ct;++j) res+=adj[np[i]][np[j]];
        return ct*(ct-1)/2-res*2;
    }
    void flip(int S){
        std::vector<int> tmp;
        for(int i=0;i<N;++i) if (S&(1<<i)) tmp.push_back(i+1);
        now[++id]=tmp;
        for(int v1:tmp) for(int v2:tmp) if (v1!=v2) adj[v1][v2]^=1;
    }
    void work(){
        tot=0;
        for(int S=0;S<(1<<N);++S) if (__builtin_popcount(S)==K) p[++tot]=S;
        int ansv=-1,nowv=0;
        for(int t=1;t<=200;++t){
            for(int i=1;i<=N;++i) for(int j=1;j<=N;++j) adj[i][j]=0;
            for(int i=1;i<=N;++i) for(int v:G[i]) adj[i][v]=1;
            std::shuffle(p+1,p+1+tot,rng);id=0;
            for(int i=1;i<=tot;++i) if (calc(p[i])>0) flip(p[i]);
            nowv=0;
            for(int i=1;i<=N;++i) for(int j=1;j<=N;++j) if (adj[i][j]) ++nowv;
            nowv/=2;
            if (nowv>=ansv){
                ansv=nowv;ansid=id;
                for(int i=1;i<=id;++i) ans[i]=now[i];
            }
        }
        report(ansv);
        for(int i=1;i<=ansid;++i) invert(ans[i]);
    }
}
namespace sub4{
    int vis[Maxn][Maxn];
    void oper(int a,int b,int c){
        vis[a][b]^=1;vis[b][c]^=1;vis[a][c]^=1;
        vis[b][a]^=1;vis[c][b]^=1;vis[c][a]^=1;
        std::vector<int> tmp;
        for(int i=1;i<=N;++i){
            if (tmp.size()==K-2) break;
            if (i==a||i==b||i==c) continue;
            tmp.push_back(i);
        }
        assert(tmp.size()==K-2);
        std::vector<int> x;
        x=tmp;x.push_back(a);x.push_back(b);invert(x);
        x=tmp;x.push_back(a);x.push_back(c);invert(x);
        x=tmp;x.push_back(c);x.push_back(b);invert(x);
    }
    void work(){
        for(int i=1;i<=N;++i) for(int j=1;j<=N;++j) vis[i][j]=(i!=j);
        for(int i=1;i<=N;++i) for(int v:G[i]) vis[i][v]=0;
        int res=0;
        for(int i=1;i<=N;++i){
            int v=N-1-G[i].size();
            if (v&1) ++res;
        }
        for(int i=1;i<=N;++i){
            int lst=-1;
            for(int j=1;j<=N;++j) if (i!=j&&vis[i][j]){
                if (lst==-1) lst=j;
                else{oper(i,j,lst);lst=-1;}
            }
        }
        int cnt=0;
        for(int i=1;i<=N;++i) for(int j=1;j<=N;++j) if (!vis[i][j]&&i!=j) ++cnt;
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    N=n;M=m;K=k;P=p;
    for(int i=1;i<=n;++i) G[i].clear();
    for(int i=0;i<m;++i){G[u[i]].push_back(v[i]);G[v[i]].push_back(u[i]);}
    if (k==2){sub1::work();return ;}
    else if (k==3){sub2::work();return ;}
    else if (cid<=2){sub3::work();return ;}
    if (k%4==0){
        int res=n*(n-1)/2;
        if ((res&1)!=(m&1)) --res;
        report(std::max(res,m));
    }
    else if (k%2==0) report(std::max(n*(n-1)/2,m));
    else{
        int res=0;
        for(int i=1;i<=n;++i){
            int v=n-1-G[i].size();
            if (v&1) ++res;
        }
        int tmp=res;res=n*(n-1)/2-res/2;
        if (k%4==1&&(res&1)!=(m&1)) --res;
        if (tmp==0) res-=2;
        report(std::max(res,m));
    }
}
