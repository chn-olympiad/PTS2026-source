#include<bits/stdc++.h>
#define int long long
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
#define lowbit(x) ((x)&-(x))
#define mid ((l+r)>>1)
#define pii pair<int,int> 

using namespace std;
const int N=2e5+5,mod=998244353;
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
int qpow(int x,int b){
    int res=1;
    while(b){
        if(b&1) res=res*x%mod;
        x=x*x%mod;b>>=1; 
    }
    return res;
}
int fac[N],inv[N];
void init(int n){
    fac[0]=1;
    for(int i=1;i<=n;i++) fac[i]=fac[i-1]*i%mod;
    inv[n]=qpow(fac[n],mod-2);
    for(int i=n-1;i>=0;i--) inv[i]=inv[i+1]*(i+1)%mod;
}
int C(int n,int m){
    if(n<m||m<0) return 0;
    return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
vector<int> g[N];
int dfn[N],tot,L[N],R[N],rev[N],st[N<<1],top,lg[N<<1],f[20][N<<1];
void dfs(int u,int fa){
    dfn[u]=++tot,rev[tot]=u;
    st[++top]=dfn[u],L[u]=top;
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs(v,u);st[++top]=dfn[u];
    }
    R[u]=top;
}
void init(){
    for(int i=1;i<=top;i++) f[0][i]=st[i];
    for(int i=2;i<=top;i++) lg[i]=lg[i>>1]+1;
    for(int j=1;(1<<j)<=top;j++) {
        for(int i=1;i+(1<<j)-1<=top;i++) {
            f[j][i]=min(f[j-1][i],f[j-1][i+(1<<(j-1))]);
        }
    }
}
int Lca(int u,int v){
    if(L[u]>R[v]) swap(u,v);
    int l=L[u],r=R[v],k=lg[r-l+1];
    return rev[min(f[k][l],f[k][r-(1<<k)+1])];
}
int rt;
struct node{
    #undef ls
    #undef rs
    #define ls(x) t[x].c[0]
    #define rs(x) t[x].c[1]
    int c[2],val,pri,sz;
}t[N];
// void add(int )
void pushup(int x){
    t[x].sz=t[ls(x)].sz+t[rs(x)].sz+1;
}
void split(int now,int k,int &x,int &y){
    if(!now) return x=y=0,void();
    if(t[now].val<=k) {
        split(rs(now),k,rs(now),y);
        x=now;
    }
    else {
        split(ls(now),k,x,ls(now));
        y=now;
    }
    pushup(now);
}
int merge(int x,int y){
    if(!x||!y) return x+y;
    if(t[x].pri<t[y].pri) {
        rs(x)=merge(rs(x),y);
        pushup(x);
        return x;
    }
    else {
        ls(y)=merge(x,ls(y));
        pushup(y);
        return y;
    }
}
int kth(int k){
    int now=rt;

}
signed main(){
    freopen("1.in","r",stdin);
    freopen("1.out","w",stdout);
    return 0;
}
/*
g++ .cpp -o 1 -std=c++14 -O2
*/
//Win@2026SX_Day1#AK!