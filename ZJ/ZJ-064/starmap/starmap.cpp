#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<int> vi;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
const int N=505;
const int M=100005;
const int inf=1e9+7;
int tid;
void init(int Tid,int T){
    tid=Tid;
}
inline void gai(vi g){
    invert(g);
}
int cnt=0,n,m,k,f[M];
vi s[M];
int e[N][N],deg[N];
void dfs(int x,vi g){
    int sz=(int)g.size();
    if(n-x+1+sz<k) return;
    if(x==n+1){
        // printf("dfs:%d\n",sz);
        // for(int x:g) printf("%d ",x);
        // puts("");
        s[++cnt]=g;
        return;
    }
    dfs(x+1,g);
    if(sz<k) g.eb(x),dfs(x+1,g);
}
void sol2(){
    for(int i=1;i<=n;i++){
        deg[i]=0;
        for(int j=1;j<=n;j++) deg[i]+=e[i][j];
    }
    vi g1,g2,g3;
    while(1){
        int id=0,u=0,v=0;
        for(int i=1;i<=n;i++) if(deg[i]<=n-3) id=i;
        if(!id) break;
        for(int i=1;i<=n;i++){
            if(i==id||e[id][i]) continue;
            if(!u) u=i;
            else v=i;
        }
        //printf("id:%d %d %d %d\n",id,u,v,deg[id]);
        g1.eb(id),g2.eb(u),g3.eb(v);
        deg[id]+=2,deg[u]++,deg[v]++;
        e[id][u]=e[id][v]=e[u][id]=e[v][id]=1;
        if(e[u][v]){
            e[u][v]=e[v][u]=0,deg[u]--,deg[v]--;
        }else{
            e[u][v]=e[v][u]=1,deg[u]++,deg[v]++;
        }
    }
    int res=0;
    for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) res+=e[i][j];
    report(res);
    int sz=(int)g1.size();
    for(int i=0;i<sz;i++){
        vi h;h.eb(g1[i]),h.eb(g2[i]),h.eb(g3[i]);
        gai(h);
    }
} 
void starmap(int nn, int mm, int kk, int mxp,vi eu,vi ev){
    cnt=0,n=nn,m=mm,k=kk;
    memset(e,0,sizeof(e));
    for(int i=0;i<m;i++) e[eu[i]][ev[i]]=e[ev[i]][eu[i]]=1;
    if(k==3) return sol2();
    vi g;dfs(1,g);
    for(int i=1;i<=cnt;i++){
        f[i]=0;
        for(int j=0;j<k;j++) for(int t=j+1;t<k;t++) f[i]+=e[s[i][j]][s[i][t]];
    }
    int res=m,mx=k*(k-1)/2;
    vi upd;
    upd.clear();
    while(1){
        int id=0;
        for(int i=1;i<=cnt;i++){
            if(mx-f[i]>f[i]) id=i;
        }
        if(!id) break;
        res+=mx-f[id]-f[id];
        for(int j=0;j<k;j++) for(int t=j+1;t<k;t++) e[s[id][j]][s[id][t]]^=1;
        //printf("id:%d\n",id);
        upd.eb(id);
        for(int i=1;i<=cnt;i++){
            f[i]=0;
            for(int j=0;j<k;j++) for(int t=j+1;t<k;t++) f[i]+=e[s[i][j]][s[i][t]];
        }
    }
    report(res);
    for(int id:upd) gai(s[id]);
}