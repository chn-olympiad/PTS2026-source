//Entering core AIC area
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
inline ll read(){
    ll x=0,f=1;char ch=getchar_unlocked();
    while(ch<'0' || ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar_unlocked();
    }
    while(ch>='0' && ch<='9'){
        x=(x<<3)+(x<<1)+(ch^48);
        ch=getchar_unlocked();
    }
    return x*f;
}
void write(ll x){
    if(x<0) putchar_unlocked('-'),x=-x;
    if(x>10) write(x/10);
    putchar_unlocked(x%10+48);
}
ll c,n,q,pos,head[200005],s,t,ox,oy,r,in[200005],root;
ll dep[200005],st[200005][22],sz[2005],sorted[2005],Ff[2005][2005];
struct Edge{
    ll v,ne;
}E[200005];
inline void addEdge(ll u,ll v){
    E[++pos]={v,head[u]};
    head[u]=pos;
}
void dfs(ll u,ll fa){
    dep[u]=dep[fa]+1;
    st[u][0]=fa;
    for(ll i=1;i<=21;i++) st[u][i]=st[st[u][i-1]][i-1];
    for(ll k=head[u],v=E[k].v;k;k=E[k].ne,v=E[k].v) if(v!=fa) dfs(v,u);
}
ll LCA(ll x,ll y){
    if(dep[x]<dep[y]) swap(x,y);
    while(dep[x]>dep[y]){
        ll del=__lg(dep[x]-dep[y]);
        x=st[x][del];
    }
    if(x==y) return x;
    for(ll i=21;i>=0;i--)
        if(st[x][i]!=st[y][i]) x=st[x][i],y=st[y][i];
    return st[x][0];
}
ll Dis(ll u,ll v){
    return dep[u]+dep[v]-2*dep[LCA(u,v)];
}
void dfs_sz(ll u,ll fa){
    sz[u]=1;
    for(ll k=head[u],v=E[k].v;k;k=E[k].ne,v=E[k].v){
        if(fa==v) continue;
        dfs_sz(v,u);
        sz[u]+=sz[v];
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read(),n=read();
    for(ll i=1,u,v;i<n;i++){
        u=read(),v=read();
        addEdge(u,v);
        addEdge(v,u);
        if(c==1) in[u]++,in[v]++;
    }
    if(c==1) for(ll i=1;i<=n;i++) if(in[i]==n-1){root=i;break;}
    dfs(1,0);
    if((c>=5 && c<=8) || (n<=2000)){
        for(ll rt=1;rt<=n;rt++){
            memset(sz,0,sizeof sz);
            dfs_sz(rt,0);
            for(ll i=1;i<=n;i++) sorted[i]=sz[i];
            stable_sort(sorted+1,sorted+n+1);
            ll m=1;
            for(ll i=2;i<=n;i++) if(sorted[m]!=sorted[i]) sorted[++m]=sorted[i];
            for(ll i=1;i<=n;i++) Ff[rt][i]=m-(lower_bound(sorted+1,sorted+m+1,sz[i])-sorted)+1;
        }
    }
    q=read();
    for(;q--;){
        s=read(),t=read(),ox=read(),oy=read(),r=read();
        if(c==2 || r==1){
            if(ox && oy) printf("%lld\n",Dis(s,t)+1);
            else if(ox+oy==1) puts("1");
            else printf("%lld\n",(s==t));
            continue;
        }
        if(c==1){
            if(s==t){
                puts("1");
                continue;
            }
            if(s!=root && t!=root){
                if(ox+oy==0) printf("%lld\n",(r>=3));
                else if(ox+oy==1) printf("%lld\n",(ll)(r>=3)+(ll)(r>=2)+(ll)(r>=1));
                else printf("%lld\n",2*((ll)(r>=3)+(ll)(r>=2)+(ll)(r>=1))+(ll)(r>=1)+2*(ll)(r>=2));
            }
            else{
                if(ox+oy==0) printf("%lld\n",(r>=2));
                else if(ox+oy==1) printf("%lld\n",(ll)(r>=2)+(ll)(r>=1));
                else printf("%lld\n",2*((ll)(r>=2)+(ll)(r>=1)));
            }
            continue;
        }
        if((c>=5 && c<=8) || (n<=2000 && !ox && !oy)){//sad
            printf("%lld\n",Ff[s][t]<=r);
            continue;
        }
    }
    return 0;
}
//AFO
