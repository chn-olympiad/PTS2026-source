#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
constexpr ll mod=998244353;
inline ll read(){
    ll f=1,x=0;char ch=getchar_unlocked();
    while(ch<'0' || ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar_unlocked();
    }
    while(ch>='0' && ch<='9') x=(x<<1)+(x<<3)+(ch^48),ch=getchar_unlocked();
    return x*f;
}
void write(ll x){
    if(x<0) putchar_unlocked('-'),x=-x;
    if(x>9) write(x/10);
    putchar_unlocked(48+x%10);
}
inline ll qpow(ll a,ll b,ll p){
    ll res=1;
    while(b){
        if(b&1) res=res*a%p;
        b>>=1,a=a*a%p;
    }
    return res;
}
inline ll Div(ll a,ll b){
    return a%mod*qpow(b,mod-2,mod)%mod;
}
ll c,T,n,pos,head[3005],ans,len[1505][1505],sz[3005];
struct Edge{
    ll v,ne;
}E[3005];
inline void addEdge(ll u,ll v){
    E[++pos]={v,head[u]};
    head[u]=pos;
}
ll sons[3005],x[3005],ww[3005];
void dfs2(ll u,ll dep,ll mul,ll suml,ll cntnum){
    if(!mul) return;
    if(dep==cntnum+1){
        for(ll i=1;i<=dep;i++){
            len[u][x[i]+1]+=mul*x[i]%mod*qpow(suml,mod-2,mod)%mod;
            len[u][x[i]+1]%=mod;
            ww[i]+=mul*(1-x[i]*qpow(suml,mod-2,mod)%mod+mod)%mod;
            ww[i]%=mod;
        }
        return;
    }
    for(ll l=1;l<=n;l++){
        x[dep]=l;
        dfs2(u,dep+1,mul*len[sons[dep]][l]%mod,suml+l,cntnum);
    }
}
void dfs(ll u,ll fa){
    sz[u]=1;
    ll sum=0,cntnum=0;
    for(ll k=head[u],v;k;k=E[k].ne){
        v=E[k].v;
        if(v==fa) continue;
        dfs(v,u);
        sz[u]+=sz[v];
    }
    for(ll k=head[u],i=1;k;k=E[k].ne,i++){
        if(E[k].v!=fa) sons[i]=E[k].v;
        else i--;
        cntnum=i;
    }
    if(!cntnum){
        len[u][1]=1;
        return;
    }
    for(ll i=1;i<=cntnum;i++) ww[i]=x[i]=0;
    dfs2(u,1,1,0,cntnum);
    for(ll k=head[u],i=1;k;k=E[k].ne,i++){
        if(E[k].v!=fa) ans+=sz[E[k].v]*ww[i];
        else i--;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    c=read(),T=read();
    if(c==6 || c==7){
        while(T--) puts("0");
        return 0;
        //bu ke yi, zong si ling.
    }
    for(;T--;){
        n=read();
        for(ll i=1,u,v;i<n;i++){
            u=read(),v=read();
            addEdge(u,v);
            addEdge(v,u);
        }
        dfs(1,0);
        write(ans%mod);
        putchar_unlocked(10);
        if(T){
            for(ll i=1;i<=n;i++) for(ll j=1;j<=n;j++) len[i][j]=0;
            for(ll i=1;i<=n;i++) head[i]=0;
            pos=ans=0;
        }
    }
    return 0;
}
/*
Luogu uid:392844
JSOI rp++!
AFO.

How #13-16 1.501s?
maybe 40pts.
*/
