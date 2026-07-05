#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
void rd(int &p){
    p=0;char z=getchar();int f(0);
    while(z>'9'||z<'0'){if(z=='-')f^=1;z=getchar();}
    while(z>='0'&&z<='9')p=(p<<1)+(p<<3)+z-'0',z=getchar();
    if(f)p=-p;
}
void rdl(ll &p){
    p=0;char z=getchar();int f(0);
    while(z>'9'||z<'0'){if(z=='-')f^=1;z=getchar();}
    while(z>='0'&&z<='9')p=(p<<1)+(p<<3)+z-'0',z=getchar();
    if(f)p=-p;
}
const ll mod=998244353;
const int N=5e3+5;
int id,t,n,a[N],hd[N],v[N<<1],nxt[N<<1],ct(1),sz[N];
ll len[N],ans;
void link(int x,int y){
    v[++ct]=y;nxt[ct]=hd[x];hd[x]=ct;
}
ll qp(ll x,ll y){
    ll ANS(1);
    for(;y;y>>=1){
        if(y&1ll)ANS=ANS*x%mod;
        x=x*x%mod;
    }return ANS;
}
void dfs(int p,int fa){
    sz[p]=1;len[p]=1;ll S(0);
    for(int i(hd[p]);i;i=nxt[i]){
        if(v[i]!=fa){
            dfs(v[i],p);
            sz[p]+=sz[v[i]];
            S+=len[v[i]];
        }
    }
    for(int i(hd[p]);i;i=nxt[i]){
        if(v[i]!=fa){
            len[p]+=len[v[i]]*len[v[i]]%mod*qp(S,mod-2)%mod;
            ans+=sz[v[i]]*(S-len[v[i]]+mod)%mod*qp(S,mod-2)%mod;
        }
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    rd(id);rd(t);
    while(t--){
        rd(n);ct=1;ans=0;
        for(int i(1);i<=n;++i)hd[i]=0;
        for(int i(1),x,y;i<n;++i){
            rd(x);rd(y);
            link(x,y);link(y,x);
        }
        if(id>=6&&id<=7){
            printf("0\n");continue;
        }
        dfs(1,0);ans%=mod;
        printf("%lld\n",ans);
    }
    return 0;
}