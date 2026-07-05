#include<iostream>
#include<vector>
#include<algorithm>
#define prk(i,l,r,k) for(int i=(l);i<=(r);i+=k)
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,l,r) for(int i=(l);i>=(r);i--)
#define ls (x<<1)
#define rs (x<<1|1)
using namespace std;
typedef long long ll;
const int maxn=5005,mod=998244353;
struct modint{
    ll x;
    modint(){}
    modint(ll x_){x=x_%mod;}
    inline modint operator+(const modint &b)const{return (x+b.x)%mod;}
    inline modint operator-(const modint &b)const{return (x-b.x+mod)%mod;}
    inline modint operator*(const modint &b)const{return (x*b.x)%mod;}
    inline modint operator+=(const modint &b){return x=(x+b.x)%mod;}
    inline modint operator-=(const modint &b){return x=(x-b.x+mod)%mod;}
    inline modint operator*=(const modint &b){return x=(x*b.x)%mod;}
};
inline modint qpow(modint a,ll b){
    modint res=1;
    while(b){
        if(b&1)res*=a;
        a*=a;
        b>>=1;
    }
    return res;
}
modint f[maxn][maxn],pre[maxn],suf[maxn][maxn],h[maxn],fac[maxn],inv[maxn],g[maxn],A[maxn],B[maxn],ans;
int siz[maxn],dep[maxn],nxt[maxn],rev[maxn],ic,it,in;
vector<int> T[maxn];
inline void NTT(modint *v,int len,int p){
    rep(v1,0,len-1)if(v1<rev[v1])swap(v[v1],v[rev[v1]]);
    prk(v1,2,len,v1){
        modint g=qpow(3,(mod-1)/v1);
        int hf=v1>>1;
        prk(v2,0,len-1,v1){
            modint gn=1;
            rep(v3,v2,v2+hf-1){
                modint kon=gn*v[v3+hf];
                v[v3+hf]=v[v3]-kon;
                v[v3]=v[v3]+kon;
                gn*=g;
            }
        }
    }
    if(!~p){
        reverse(v+1,v+len);
        modint inv=qpow(len,mod-2);
        rep(v1,0,len-1)v[v1]*=inv;
    }
}
inline void dfs(int x,int fa){
    h[x]=0;
    siz[x]=1;
    dep[x]=dep[fa]+1;
    for(int v:T[x])if(v!=fa){
        dfs(v,x);
    }
    rep(v1,0,siz[x])pre[v1]=0;
    int lst=0;
    suf[0][0]=1;
    for(int v:T[x])if(v!=fa){
        rep(v1,0,siz[x]+siz[v])suf[v][v1]=0;
        rep(v1,0,siz[x])rep(v2,1,siz[v]){
            suf[v][v1+v2]+=suf[lst][v1]*f[v][v2];
            // cout<<x<<' '<<v<<' '<<suf[lst][v1].x<<' '<<f[v][v2].x<<' '<<v1<<' '<<v2<<endl;
        }
        siz[x]+=siz[v];
        nxt[v]=lst;
        lst=v;
    }
    rep(v1,0,siz[x])f[x][v1]=0;
    reverse(T[x].begin(),T[x].end());
    pre[0]=1;
    int crs=0;
    // rep(v1,0,siz[x])cout<<f[x][v1].x<<' ';
    // cout<<endl;
    for(int v:T[x])if(v!=fa){
        // cout<<x<<'-'<<v<<' '<<nxt[v]<<endl;
        // rep(v1,0,crs)cout<<pre[v1].x<<' ';
        // cout<<endl;
        // rep(v1,0,siz[x]-siz[v]-crs)cout<<suf[nxt[v]][v1].x<<' ';
        // cout<<endl;
        int len=1;
        while(siz[x]-siz[v]+1>len)len<<=1;
        rep(v1,1,len-1){
            A[v1]=B[v1]=0;
            rev[v1]=(rev[v1>>1]>>1)|(v1&1?len>>1:0);
            // cout<<v1<<' '<<rev[v1]<<endl;
        }
        rep(v1,0,crs)A[v1]=pre[v1];
        rep(v1,0,siz[x]-siz[v]-crs)B[v1]=suf[nxt[v]][v1];
        // rep(v1,0,len-1)cout<<A[v1].x<<' ';
        // cout<<endl;
        // rep(v1,0,len-1)cout<<B[v1].x<<' ';
        // cout<<endl;
        NTT(A,len,1);
        NTT(B,len,1);
        // rep(v1,0,len-1)cout<<A[v1].x<<' ';
        // cout<<endl;
        rep(v1,0,len-1)A[v1]*=B[v1];
        NTT(A,len,-1);
        // rep(v1,0,len-1)cout<<A[v1].x<<' ';
        // cout<<endl;
        // cout<<endl;
        rep(v1,1,siz[v])rep(v2,0,siz[x]-siz[v]){
            modint kon=f[v][v1]*A[v2]*v1*inv[v1+v2];
            f[x][v1+1]+=kon;
            // cout<<v1<<','<<kon.x<<endl;
            h[v]+=kon;
        }
        rep(v1,0,crs+siz[v])g[v1]=0;
        rep(v1,0,crs)rep(v2,0,siz[v])g[v1+v2]+=pre[v1]*f[v][v2];
        rep(v1,0,crs+siz[v])pre[v1]=g[v1];
        crs+=siz[v];
    }
    if(siz[x]==1){
        f[x][1]=1;
    }
    // cout<<x<<endl;
    // rep(v1,0,siz[x])cout<<f[x][v1].x<<' ';
    // cout<<endl;
}
inline void getans(int x,int fa,modint sum){
    sum+=modint(fa>0)-h[x];
    ans+=sum;
    // cout<<x<<' '<<h[x].x<<' '<<(inv[3]).x<<' '<<sum.x<<endl;
    for(int v:T[x])if(v!=fa){
        getans(v,x,sum);
    }
}
inline void work(){
    fac[0]=1;
    rep(v1,1,in)fac[v1]=fac[v1-1]*v1;
    inv[in]=qpow(fac[in],mod-2);
    per(v1,in,1)inv[v1-1]=inv[v1]*v1;
    rep(v1,1,in)inv[v1]*=fac[v1-1];
    // cout<<inv[3].x<<endl;
    rep(v1,1,in)T[v1].clear();
    rep(v1,1,in-1){
        int iu,iv;
        scanf("%d %d",&iu,&iv);
        T[iu].push_back(iv);
        T[iv].push_back(iu);
    }
    dfs(1,0);
    ans=0;
    getans(1,0,0);
    printf("%lld\n",ans.x);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>ic>>it;
    while(it--){
        scanf("%d",&in);
        work();
        // break;
    }
    return 0;
}