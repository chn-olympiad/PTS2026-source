#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e3+5,mod=998244353;
int sid,T,n,head[N],Next[N<<1],ver[N<<1],tot,son[N],dep[N],siz[N];
ll f[N][N],ff[N],h[N][N],hh[N],inv[N],ans;
ll power(ll x,int y){
    ll z=1;
    for(;y;y>>=1){
        if(y&1)z=z*x%mod;
        x=x*x%mod;
    }
    return z;
}
void add(ll &x,ll y){
    x=(x+y)%mod;
}
void insert(int x,int y){
    ver[++tot]=y,Next[tot]=head[x],head[x]=tot;
}
void dfs(int x,int fa){
    dep[x]=siz[x]=1;
    for(int i=head[x];i;i=Next[i]){
        int y=ver[i];
        if(y!=fa)dfs(y,x),dep[x]=max(dep[x],dep[y]+1),siz[x]+=siz[y];
    }
    if(x!=1)add(ans,siz[x]);
    // cout<<"  "<<x<<' '<<siz[x]<<' '<<head[x]<<endl;
    for(int i=0;i<=dep[x];++i)f[x][i]=0;
    if(siz[x]==1){
        f[x][1]=1;
        // for(int i=0;i<=dep[x];++i)printf("  %d %d:%lld\n",x,i,f[x][i]);
        return;
    }
    int cnt=0;
    for(int i=head[x];i;i=Next[i]){
        int y=ver[i];
        if(y!=fa)son[++cnt]=y;
    }
    h[0][0]=hh[0]=1;
    int now=0,sum=0;
    for(int i=1;i<=cnt;++i)sum+=dep[son[i]];
    for(int i=1;i<=cnt;++i){
        int y=son[i];
        now+=dep[y];
        for(int j=0;j<=sum;++j)h[i][j]=0;
        for(int j=0;j<=now;++j){
            h[i][j]=0;
            for(int k=0;k<=dep[y]&&k<=j;++k){
                add(h[i][j],h[i-1][j-k]*f[y][k]%mod);
                // if(j==12)cout<<"         "<<k<<' '<<f[y][k]<<' '<<h[i-1][j-k]<<' '<<h[i][j]<<endl;
            }
            // printf("  %d %d %d:%lld\n",x,y,j,h[i][j]);
        }
    }
    now=0;
    for(int j=1;j<=sum;++j)hh[j]=0;
    for(int i=cnt;i;--i){
        int y=son[i];
        now+=dep[y];
        for(int j=0;j<=sum;++j)ff[j]=0;
        for(int j=0;j<=sum-now;++j)
            for(int k=0;k<=now-dep[y];++k)add(ff[j+k],h[i-1][j]*hh[k]%mod);
        // for(int j=0;j<=sum-dep[y];++j)printf("    %d %d %d:%lld\n",x,i,j,hh[j]);
        for(int j=0;j<=dep[y];++j)
            for(int k=0;k<=sum-dep[y];++k){
                ll v=ff[k]*f[y][j]%mod*j%mod*inv[j+k]%mod;
                add(f[x][j+1],v),add(ans,mod-v*siz[y]%mod);
            }
        for(int j=now;j>=0;--j){
            hh[j]=hh[j]*f[y][0]%mod;
            for(int k=1;k<=dep[y]&&k<=j;++k){
                add(hh[j],hh[j-k]*f[y][k]%mod);
            }
        }
    }
    // for(int i=0;i<=dep[x];++i)printf("  %d %d:%lld\n",x,i,f[x][i]);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<N;++i)inv[i]=power(i,mod-2);
    // cout<<(inv[27*11]*2+inv[54*10]*5+inv[6*12]+inv[27*12]*4+inv[27*11]*5+inv[3*13])%mod<<endl;
    // cout<<inv[54]*5%mod<<' '<<inv[27]*7%mod<<' '<<inv[54]*17%mod<<' '<<inv[3]<<endl;
    scanf("%d%d",&sid,&T);
    while(T--){
        scanf("%d",&n);
        for(int i=1;i<=n;++i)head[i]=0;
        tot=ans=0;
        for(int i=1;i<n;++i){
            int x,y;
            scanf("%d%d",&x,&y);
            insert(x,y),insert(y,x);
            // cout<<"  "<<x<<' '<<y<<endl;
        }
        dfs(1,0);
        printf("%lld\n",ans);
    }
    return 0;
}

/*
12:32
ying bu liao yi dian
shi bai de ren sheng
T1 ying gai shi ren jun tong guo ba
*/