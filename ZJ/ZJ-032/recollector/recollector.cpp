#include <bits/stdc++.h>
using namespace std;
const int maxn=5005;
const int mod=998244353;
int read(){
    int ret=0,f=1;char ch=getchar();
    while(!isdigit(ch)){if(ch=='-')f=-f;ch=getchar();}
    while( isdigit(ch)){ret=(ret<<3)+(ret<<1)+(ch&15);ch=getchar();}
    return ret*f;
}
int c,T,n;
vector<int> G[maxn];
int siz[maxn],f[maxn][maxn],h[maxn][maxn],tmp[maxn],ivi[maxn],F[maxn];
int quick_pow(int a,int b){
    int ret=1;
    while(b){
        if(b&1) ret=1ll*ret*a%mod;
        a=1ll*a*a%mod;b>>=1;
    }
    return ret;
}
int frac(int A,int B){return 1ll*A*ivi[B]%mod;}
void DFS(int u,int fa){
    siz[u]=0;
    h[u][0]=1;
    for(int v:G[u]){
        if(v==fa) continue;
        DFS(v,u);
        for(int i=0;i<=siz[u]+siz[v];++i) tmp[i]=0;
        for(int l=0;l<=siz[u];++l){
            for(int d=1;d<=siz[v];++d){
                tmp[l+d]=(tmp[l+d]+1ll*h[u][l]*f[v][d])%mod;
            }
        }
        siz[u]+=siz[v];
        for(int i=0;i<=siz[u];++i) h[u][i]=tmp[i];
    }
    for(int v:G[u]){
        if(v==fa) continue;
        for(int i=0;i<=siz[u]-siz[v];++i) tmp[i]=0;
        int siu=siz[u]-siz[v],siv=siz[v];
        while(!f[v][siv]) siv--;
        int inv=quick_pow(f[v][siv],mod-2);
        for(int del=0;del<=siu;++del){
            int res=h[u][siu+siv-del];
            for(int t=max(0,del-siv);t<=del-1;++t){
                res=(res-1ll*tmp[siu-t]*f[v][siv-(del-t)]%mod+mod)%mod;
            }
            tmp[siu-del]=1ll*res*inv%mod;
        }
        for(int l=1;l<=siv;++l){
            for(int d=0;d<=siu;++d){
                int val=1ll*frac(l,l+d)*f[v][l]%mod*tmp[d]%mod;
                F[v]=(F[v]+val)%mod;
                f[u][l]=(f[u][l]+val)%mod;
            }
        }
        F[v]=(1-F[v]+mod)%mod;
    }
    if(siz[u]==0) f[u][0]=1;
    for(int i=siz[u];i>=0;--i) f[u][i+1]=f[u][i];siz[u]++;f[u][0]=0;
    int tmp=0;
    for(int i=0;i<=siz[u];++i) tmp=(tmp+f[u][i])%mod;
    assert(tmp==1);
    return ;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    c=read(),T=read();
    while(T--){
        n=read();
        for(int i=1;i<=n;++i) ivi[i]=quick_pow(i,mod-2);
        for(int i=1;i<=n-1;++i){
            int u=read(),v=read();
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        DFS(1,0);
        int ans=0;
        for(int i=1;i<=n;++i) ans=(ans+1ll*F[i]*siz[i])%mod;
        printf("%d\n",ans);
        for(int i=1;i<=n;++i){
            G[i].clear();
            for(int t=0;t<=siz[i];++t){
                f[i][t]=h[i][t]=0;
            }
            siz[i]=0;F[i]=0;
        }
    }
    return 0;
}