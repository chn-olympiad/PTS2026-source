#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
const int mod=998244353;
int c,t,n,u,v,inv[5100],siz[5100],h[5100],f[5100][5100],f1[5100][5100],f2[5100][5100],s1[5100],s2[5100],dp[5100][5100],ans[5100],ans1;
vector<int>e[5100];
inline int Pow(int x,int y){
    int s=1;
    while(y){
        if(y&1)s=1ll*s*x%mod;
        x=1ll*x*x%mod;
        y>>=1;
    }
    return s;
}
void dfs(int u,int fa){
    siz[u]=h[u]=1;
    if(e[u].size()==1&&u!=1){
        //cout<<u<<"!"<<endl;
        dp[u][1]=1;
        return ;
    }
    int sh=0;
    for(int v:e[u]){
        if(v==fa)continue;
        dfs(v,u);
        sh+=h[v];
        h[u]=max(h[u],h[v]+1);
        siz[u]+=siz[v];
    }
    //cout<<u<<':'<<endl;
    int v,lst=0,v1,v2;
    for(int v1=0;v1<e[u].size();v1++){
        v=e[u][v1];
        if(v==fa)continue;
        for(int i=s1[lst];i>=0;i--){
            for(int j=1;j<=h[v];j++){
                f1[v][i+j]=(f1[v][i+j]+1ll*f1[lst][i]*dp[v][j])%mod;
            }
        }
        s1[v]=s1[lst]+h[v];
        lst=v;
    }
    lst=0;
    for(int v1=e[u].size()-1;v1>=0;v1--){
        v=e[u][v1];
        if(v==fa)continue;
        for(int i=s2[lst];i>=0;i--){
            for(int j=1;j<=h[v];j++){
                f2[v][i+j]=(f2[v][i+j]+1ll*f2[lst][i]*dp[v][j])%mod;
            }
        }
        s2[v]=s2[lst]+h[v];
        lst=v;
    }
    for(int v0=0;v0<e[u].size();v0++){
        v=e[u][v0];
        if(v==fa)continue;
        v1=v0-1;
        if(v1<0)v1=0;
        else if(e[u][v1]==fa){
            v1--;
            if(v1<0)v1=0;
            else v1=e[u][v1];
        }
        else v1=e[u][v1];
        v2=v0+1;
        if(v2>e[u].size()-1)v2=0;
        else if(e[u][v2]==fa){
            v2++;
            if(v2>e[u].size()-1)v2=0;
            else v2=e[u][v2];
        }
        else v2=e[u][v2];
        //cout<<v1<<' '<<v2<<endl;
        for(int i=0;i<=siz[u];i++)f[u][i]=0;
        for(int i=0;i<=s1[v1];i++){
            for(int j=0;j<=s2[v2];j++){
                f[u][i+j]=(f[u][i+j]+1ll*f1[v1][i]*f2[v2][j])%mod;
            }
        }
        //cout<<"f:";
        //for(int i=0;i<=siz[u];i++)cout<<f[u][i]<<' ';
        //cout<<endl;
        for(int i=1;i<=h[v];i++){
            for(int j=0;j<=sh-h[v];j++){
                ans[v]=(ans[v]+1ll*f[u][j]*dp[v][i]%mod*i%mod*inv[i+j])%mod;
                dp[u][i+1]=(dp[u][i+1]+1ll*f[u][j]*dp[v][i]%mod*i%mod*inv[i+j])%mod;
            }
        }
    }
    //for(int i=0;i<=siz[u];i++)cout<<dp[u][i]<<" ";
    //cout<<endl;
}
void dfs1(int u,int fa){
    if(u>1)ans[u]=(ans[fa]+1ll-ans[u]+mod)%mod;
    for(int v:e[u]){
        if(v==fa)continue;
        dfs1(v,u);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--){
        scanf("%d",&n);
        for(int i=1;i<=n;i++)inv[i]=Pow(i,mod-2);
        for(int i=1;i<=n;i++)e[i].clear();
        for(int i=0;i<=n;i++){
            for(int j=0;j<=n;j++)dp[i][j]=f1[i][j]=f2[i][j]=0;
            s1[i]=s2[i]=ans[i]=0;
        }
        for(int i=1;i<n;i++){
            scanf("%d%d",&u,&v);
            e[u].push_back(v);
            e[v].push_back(u);
        }
        f1[0][0]=f2[0][0]=1;
        dfs(1,0);
        //cout<<"ans:";
        //for(int i=1;i<=n;i++)cout<<ans[i]<<' ';
        //cout<<endl;
        dfs1(1,0);
        //for(int i=1;i<=n;i++)cout<<ans[i]<<" ";
        //cout<<endl;
        ans1=0;
        for(int i=1;i<=n;i++)ans1=(ans1+ans[i])%mod;
        printf("%d\n",ans1);
    }
    return 0;
}
/*
cd ~/FJ-SX0034/recollector
g++ -o recollector.o recollector.cpp -std=gnu++14 -O2 -static
-std=gnu++14 -O2 -static
./recollector.o
*/