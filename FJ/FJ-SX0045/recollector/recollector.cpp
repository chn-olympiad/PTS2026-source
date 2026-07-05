#include<bits/stdc++.h>
#define ll long long
using namespace std;const int N=5010,M=998244353;
ll c,t,n,f[N][N],A,h[N],u[N];basic_string<int>e[N];
int l[N],r[N],z[N],hl,hr,ul,ur;
ll R(){ll a=0;char c=getchar();for(;c<48||c>57;c=getchar());
    for(;c>47&&c<58;c=getchar())a=(a<<3)+(a<<1)+(c^48);return a;
}
ll K(ll x){ll a=1,y=M-2;for(;y;y>>=1,x=x*x%M)if(y&1)a=a*x%M;return a;}
void d(ll&x,ll y){x+=y;if(x>=M)x-=M;}
void bd(int x,int F){z[x]=1;
    for(int y:e[x])if(y^F)bd(y,x),z[x]+=z[y];
    if(z[x]==1){f[x][1]=1,l[x]=r[x]=1;return;}
    memset(f[x],0,sizeof f[x]);l[x]=N,r[x]=0;
    for(int y:e[x])if(y^F){d(A,z[y]),h[0]=1,hl=hr=0;
        for(int Y:e[x])if(Y^F&&Y^y){ul=hl+l[Y],ur=hr+r[Y];
            for(int i=l[Y];i<=r[Y];i++)for(int j=hl;j<=hr;j++)
                d(u[i+j],f[Y][i]*h[j]%M);
            for(int i=ul;i<=ur;i++)h[i]=u[i],u[i]=0;hl=ul,hr=ur;
        }for(int i=hl;i<=hr;h[i]=0,i++)for(int j=l[y];j<=r[y];j++){
            ll t=f[y][j]*h[i]%M*j%M*K(i+j)%M;
            d(A,M-t*z[y]%M),d(f[x][j+1],t);
        }l[x]=min(l[x],l[y]+1),r[x]=max(r[x],r[y]+1);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(c=R(),t=R();t--;){n=R(),A=0;for(int i=1;i<=n;i++)e[i].clear();
        for(int i=1,x,y;i<n;i++)x=R(),y=R(),e[x]+=y,e[y]+=x;
        bd(1,0);printf("%lld\n",A);
    }return 0;
}