#include<bits/stdc++.h>
#define int long long
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
#define mid ((l+r)>>1)
#define lowbit(x) ((x)&-(x))
#define pii pair<int,int> 

using namespace std;
const int N=2e5+5,mod=998244353,base=103;
bool ST;
int qpow(int x,int b){
    int res=1;
    while(b){
        if(b&1) res=res*x%mod;
        x=x*x%mod;b>>=1;
    }
    return res;
}
int qp[N],inv[N];
void init() {
    qp[0]=1;for(int i=1;i<N;i++) qp[i]=qp[i-1]*base%mod;
    int Inv=qpow(base,mod-2);
    inv[0]=1;for(int i=1;i<N;i++) inv[i]=inv[i-1]*Inv%mod;
}
inline int read(){
    int x=0,f=1;char c=getchar();
    while(c<'0'||c>'9') {if(c=='-') f=-1;c=getchar();}
    while(c>='0'&&c<='9') {x=x*10+c-'0';c=getchar();}
    return f*x;
}
inline void print(int x){
    if(x>9) print(x/10);
    putchar(x%10+'0');
}
int c,n,Q;
vector<int> g[N];
vector<int> hv[N],hs[N];
struct quest{
    int i,t,ox,oy,r;
};
vector<quest> q[N];  
bool cmp(int u,int v){
    int m=min(hv[u].size(),hv[v].size());
    int l=0,r=m-1;
    while(l<=r) {
        if(hs[u][mid]==hs[v][mid]) l=mid+1;
        else r=mid-1;
    }
    if(l<m) return hv[u][l]>hv[v][l];
    if(hv[u].size()==hv[v].size()) return 0;
    return hv[u].size()<hv[v].size();
}
int tot;
int f[N],dep[N],rk[N];
vector<int> p[N];
void dfs(int u,int fa){
    f[u]=fa;dep[u]=1;
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs(v,u);dep[u]=max(dep[u],dep[v]+1);
    }
    p[dep[u]].push_back(u);
}
int ans[N];


void solve1(){
    int rt=0;
    for(int i=1;i<=n;i++) if(g[i].size()==n-1) rt=i;
    // cerr<<"rt="<<rt<<'\n';
    for(int i=1;i<=n;i++) {
        int s=i,t,k;
        for(quest now:q[i]) {
            t=now.t;if(now.r==0) continue;
            if(s==t) {ans[now.i]=1;continue;}
            if(now.ox==0&&now.oy==0) {
                if(s==rt) {
                    k=(t!=rt)+1;
                    ans[now.i]=(k<=now.r);
                } 
                else {
                    if(t==s) k=1;
                    else if(t==rt) k=2;
                    else k=3;
                    ans[now.i]=(k<=now.r);
                }
            }else if(now.ox==0&&now.oy==1) {
                if(s==rt) {
                    if(now.r>=2) ans[now.i]=2;
                    else if(now.r>=1) ans[now.i]=1;
                    else ans[now.i]=0;
                }
                else {
                    if(t==rt) {
                        if(now.r>=2) ans[now.i]=2;
                        else if(now.r>=1) ans[now.i]=1;
                        else ans[now.i]=0;
                    }
                    else if(t==s) ans[now.i]=1;
                    else {
                        ans[now.i]=min(3ll,now.r);
                    }
                }
            }else if(now.ox==1&&now.oy==0) {
                if(s==rt) {
                    if(t==s) ans[now.i]=1;
                    else {
                        ans[now.i]=min(now.r,2ll);
                    }
                }
                else {
                    if(t==rt) {
                        ans[now.i]=min(now.r,2ll);
                    }
                    else if(t==s) {
                        ans[now.i]=1;
                    }
                    else {
                        ans[now.i]=min(now.r,3ll);
                    }
                }
            }else {
                if(s==t) {ans[now.i]=1;continue;}
                if(s==rt||t==rt) {
                    ans[now.i]=2ll*min(now.r,2ll);
                }
                else {
                    if(now.r>=3) ans[now.i]=9;
                    else if(now.r==2) ans[now.i]=7;
                    else ans[now.i]=3;
                }
            }
        }
    }
    for(int i=1;i<=Q;i++) {
        print(ans[i]);putchar('\n');
    }
}


int F[20][N];
void dfs1(int u,int fa){
    F[0][u]=fa;dep[u]=dep[fa]+1;
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs1(v,u);
    }
}
int Lca(int u,int v){
    if(dep[u]<dep[v]) swap(u,v);
    int k=dep[u]-dep[v];
    for(int i=18;i>=0;i--) {
        if((k>>i)&1) u=F[i][u];
    } 
    if(u==v) return u;
    for(int i=18;i>=0;i--) {
        if(F[i][u]!=F[i][v]) u=F[i][u],v=F[i][v];
    }
    return F[0][u];
}
void solve2(){
    dfs1(1,0);
    for(int j=1;(1<<j)<=n;j++) 
        for(int i=1;i<=n;i++)
            F[j][i]=F[j-1][F[j-1][i]];
    for(int i=1;i<=n;i++) {
        for(quest now:q[i]) {
            if(now.r==0) {ans[now.i]=0;continue;}
            if(now.ox+now.oy==1) ans[now.i]=1;
            else if(now.ox+now.oy==0) ans[now.i]=0;
            else {
                int lc=Lca(i,now.t);
                ans[now.i]=dep[i]+dep[now.t]-dep[lc]*2+1;
            }
        }
    }
    for(int i=1;i<=Q;i++) {
        print(ans[i]);putchar('\n');
    }
}
bool ED;
signed main(){
    // cerr<<(&ED-&ST)/1048576.0<<'\n';
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    init();
    c=read(),n=read();
    for(int i=1;i<n;i++) {
        int u=read(),v=read();
        g[u].push_back(v);
        g[v].push_back(u);
    }
    Q=read();
    for(int i=1;i<=Q;i++) {
        int s=read(),t=read(),ox=read(),oy=read(),r=read();
        q[s].push_back(quest{i,t,ox,oy,r});
    }
    if(c==1) {
        solve1();
        return 0;
    }
    else if(c==2) {
        solve2();
        return 0;
    }
    for(int x=1;x<=n;x++) {
        if(!q[x].size()) continue;
        for(int i=1;i<=n;i++) hv[i].clear(),hs[i].clear(),p[i].clear();
        dfs(x,0);
        tot=n;
        for(int i=1;i<=dep[x];i++) {

            for(int j:p[i]) {
                sort(hv[j].begin(),hv[j].end(),[](int x,int y){return x<y;});
                int lst=0;
                for(int k=0;k<hv[j].size();k++) {
                    hs[j].push_back((lst*base+hv[j][k]+1)%mod);
                    lst=hs[j][k];
                }
            }
            sort(p[i].begin(),p[i].end(),cmp);
            for(int j=0;j<p[i].size();j++) {
                int k=j;
                while(k<p[i].size()-1) {
                    if(k==p[i].size()-1) break;
                    if(hv[p[i][k]].size()!=hv[p[i][k+1]].size()) break;
                    int sz=hv[p[i][k]].size()-1;
                    if(sz==-1) {tot--,k++;continue;}
                    if(hs[p[i][k]][sz]!=hs[p[i][k+1]][sz]) break;
                    tot--;k++;
                }
                for(int now=j;now<=k;now++) {
                    rk[p[i][now]]=tot;
                    for(int x:hv[p[i][now]]) 
                    hv[f[p[i][now]]].push_back(x);
                    hv[f[p[i][now]]].push_back(rk[p[i][now]]);
                }
                j=k;
                tot--;
            }

        }
        for(quest now:q[x]) {
            ans[now.i]=(rk[now.t]<=now.r);
        }
    }
    for(int i=1;i<=Q;i++) {
        print(ans[i]);putchar('\n');
    }
    

    return 0;
}
/*
g++ industry.cpp -o 1. -std=c++14 -O2 

TeamA$2026SX_Day2*AC~
*/