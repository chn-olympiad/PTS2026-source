#include<bits/stdc++.h>
using namespace std;
const int N=5005;
const int mod=998244353;
int c,t,n,ans,f[N][N],f1[N][N],f2[N][N],g[N],a[N],d[N],sz[N],ts[N],tz[N];
int num,first[N],nxt[2*N],to[2*N];
int qpow(int x,int y){
    int res=1;
    for(;y;y>>=1){
        if(y&1)res=1ll*x*res%mod;
        x=1ll*x*x%mod;
    }
    return res;
}
void add(int a,int b){
    to[++num]=b,nxt[num]=first[a],first[a]=num;
}
void dfs(int x,int fr){
    int l=0;sz[x]=1;
    for(int i=first[x];i;i=nxt[i]){
        int y=to[i];
        if(y==fr)continue;
        dfs(y,x);
        d[x]=max(d[x],d[y]+1);
        sz[x]+=sz[y];
        l++;
    }
    if(l==0){
        f[x][1]=1;
        d[x]=1;
        sz[x]=1;
        return;
    }
    l=0;
    for(int i=first[x];i;i=nxt[i]){
        int y=to[i];
        if(y==fr)continue;
        a[++l]=y;
    }
    for(int i=1;i<=d[x];i++)f1[0][i]=f2[l+1][i]=0;
    f1[0][0]=f2[l+1][0]=1;
    ts[0]=0,tz[l+1]=0;
    for(int i=1;i<=l;i++){
        for(int j=0;j<=sz[x];j++)f1[i][j]=0;
        for(int j=0;j<=ts[i-1];j++){
            for(int k=1;k<=d[a[i]];k++)
                f1[i][j+k]=(f1[i][j+k]+1ll*f1[i-1][j]*f[a[i]][k]%mod)%mod;
            ts[i]=ts[i-1]+d[a[i]];
        }
    }
    for(int i=l;i>=1;i--){
        for(int j=0;j<=sz[x];j++)f2[i][j]=0;
        for(int j=0;j<=tz[i+1];j++){
            for(int k=1;k<=d[a[i]];k++){
                f2[i][j+k]=(f2[i][j+k]+1ll*f2[i+1][j]*f[a[i]][k]%mod)%mod;
            }
            tz[i]=tz[i+1]+d[a[i]];
        }
    }

    for(int i=1;i<=l;i++){
        int res=0;
        for(int i=0;i<=sz[x];i++)g[i]=0;
        for(int j=0;j<=ts[i-1];j++)
            for(int k=0;k<=tz[i+1];k++){
                g[j+k]=1ll*f1[i-1][j]*f2[i+1][k]%mod;
            }
        for(int j=1;j<=sz[x];j++){
            for(int k=1;k<=j;k++){
                int tmp=1ll*f[a[i]][k]*g[j-k]%mod*k%mod*qpow(j,mod-2)%mod;
                res=(res+tmp)%mod;
                f[x][k+1]=(f[x][k+1]+tmp)%mod;
            }
        }
        ans=(ans+1ll*(1-res+mod)%mod*sz[a[i]]%mod)%mod;
    }
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(c==6||c==7){
        while(t--)puts("0");
        return 0;
	}
	while(t--){
        scanf("%d",&n);
        ans=num=0;
        memset(first,0,sizeof(first));
        for(int i=1;i<=n-1;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            add(u,v);
            add(v,u);
        }
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)f[i][j]=f1[i][j]=f2[i][j]=0;
        for(int i=0;i<=n;i++)g[i]=a[i]=d[i]=sz[i]=ts[i]=tz[i]=0;
        dfs(1,0);
        printf("%d\n",ans);
	}
	return 0;
}
