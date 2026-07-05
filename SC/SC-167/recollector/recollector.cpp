#include<cstdio>
#include<vector>
#include<algorithm>
#define N 5005
int n,u,v,ans,mod=998244353;
int size[N],maxlen[N],inv[N];
std::vector<int>G[N],child[N];
void df0(int now,int fa=0){
    size[now]=maxlen[now]=1;
    for(int i:G[now])if(i-fa)df0(i,now),child[now].push_back(i),size[now]+=size[i],maxlen[now]=std::max(maxlen[now],maxlen[i]+1);
    if(now-1)ans+=size[now];
}
int f[N][N],ll[N][N],rr[N][N],nown,mm[N],lmaxlensum[N],rmaxlensum[N];
void dfs(int now,int fa=0){
    for(int i:child[now])dfs(i,now);
    nown=child[now].size();
    if(!nown){
        f[now][1]=1;
        return;
    }
    for(int i=1;i<=maxlen[now];i++)f[now][i]=0;
    lmaxlensum[0]=rmaxlensum[nown+1]=0,ll[0][0]=rr[nown+1][0]=1;

    for(int i=1;i<=nown;i++){
        int cur=child[now][i-1];
        lmaxlensum[i]=lmaxlensum[i-1]+maxlen[cur];
        for(int j=0;j<=lmaxlensum[i];j++)ll[i][j]=0;
        for(int j=0;j<=maxlen[cur];j++)for(int k=0;k<=lmaxlensum[i-1];k++)ll[i][j+k]=(ll[i][j+k]+1ll*ll[i-1][k]*f[cur][j])%mod;
    }
    for(int i=nown;i;i--){
        int cur=child[now][i-1];
        rmaxlensum[i]=rmaxlensum[i+1]+maxlen[cur];
        for(int j=0;j<=rmaxlensum[i];j++)rr[i][j]=0;
        for(int j=0;j<=maxlen[cur];j++)for(int k=0;k<=rmaxlensum[i+1];k++)rr[i][j+k]=(rr[i][j+k]+1ll*rr[i+1][k]*f[cur][j])%mod;
    }
    for(int i=1;i<=nown;i++){
        int cur=child[now][i-1];
        for(int j=0;j<=lmaxlensum[i-1]+rmaxlensum[i+1];j++)mm[j]=0;
        for(int j=0;j<=lmaxlensum[i-1];j++)for(int k=0;k<=rmaxlensum[i+1];k++)mm[j+k]=(mm[j+k]+ll[i-1][j]*1ll*rr[i+1][k])%mod;
        for(int j=0;j<=lmaxlensum[i-1]+rmaxlensum[i+1];j++)for(int k=0;k<=maxlen[cur];k++){
            int p=mm[j]*1ll*f[cur][k]%mod*k%mod*inv[j+k]%mod;
            // printf("%d %d %d %d %d %d %d %d\n",now,i,cur,j,k,mm[j],f[cur][k],p);
            ans=(ans+mod-p*1ll*size[cur]%mod)%mod,f[now][k+1]=(f[now][k+1]+p)%mod;
        }
    }
}
void Main(){
    scanf("%d",&n),ans=0;
    for(int i=1;i<=n;i++)G[i].clear(),child[i].clear();
    for(int i=1;i<n;i++){
        scanf("%d%d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    df0(1),dfs(1),printf("%d\n",ans);
    // for(int i=1;i<=n;i++)for(int j=0;j<=maxlen[i];j++)printf("%d %d %d\n",i,j,f[i][j]);
}
int qpow(int a,int x){int s=1;for(;x;x>>=1,a=1ll*a*a%mod)if(x&1)s=1ll*s*a%mod;return s;}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<N;i++)inv[i]=qpow(i,mod-2);
    int c,t;
    scanf("%d%d",&c,&t);
    while(t--)Main();
}