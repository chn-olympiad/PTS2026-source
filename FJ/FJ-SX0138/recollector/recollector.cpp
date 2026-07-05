#include<bits/stdc++.h>
using namespace std;
const int mod=998244353,N=5010;
vector<int> vec[N],son[N];
int f[N][N],p[N][N],s[N][N],siz[N],inv[N],dep[N],ans=0,res=0;
void dfs(int x,int fa){
    siz[x]=dep[x]=1;
    int sss=0;
    for(int y:vec[x]){
        if(y==fa)continue;
        son[x].push_back(y);
        dfs(y,x);
        siz[x]+=siz[y];
        sss+=dep[y];
        dep[x]=max(dep[x],dep[y]+1);
        res=(res+siz[y])%mod;
    }
    int m=son[x].size()-1;
    if(!m){
        f[x][1]=1;
        return ;
    }
    for(int i=0;i<=m+1;i++){
        for(int j=0;j<=sss;j++)p[i][j]=s[i][j]=0;
    }
    sss=0;
    p[0][0]=1;
    for(int i=1;i<=m;i++){
        int y=son[x][i];
        sss+=dep[y];
        for(int j=1;j<=dep[y];j++){
            for(int k=j;k<=sss;k++)p[i][k]=(p[i][k]+1ll*p[i-1][k-j]*f[y][j]%mod)%mod;
        }
    }
    sss=0;
    s[m+1][0]=1;
    for(int i=m;i>=1;i--){
        int y=son[x][i];
        sss+=dep[y];
        for(int j=1;j<=dep[y];j++){
            for(int k=j;k<=sss;k++)s[i][k]=(s[i][k]+1ll*s[i+1][k-j]*f[y][j]%mod)%mod;
        }
    }
    for(int i=1;i<=m;i++){
        int y=son[x][i];
        for(int u=0;u<=sss-dep[y];u++){
            int sum=0;
            for(int pr=0;pr<=u;pr++)sum=(sum+1ll*p[i-1][pr]*s[i+1][u-pr]%mod)%mod;
            for(int j=1;j<=dep[y];j++){
                int ppp=1ll*sum*f[y][j]%mod*j%mod*inv[j+u]%mod;
                f[x][j+1]=(f[x][j+1]+ppp)%mod;
                ans=(ans+1ll*siz[y]*ppp%mod)%mod;
            }
        }
    }
}
void solve(){
    int n;
    scanf("%d",&n);
    for(int i=1;i<=n;i++){
        vec[i].clear();
        son[i].clear();
        son[i].push_back(0);
        for(int j=1;j<=n;j++)f[i][j]=0;
    }
    for(int i=1,x,y;i<n;i++){
        scanf("%d%d",&x,&y);
        vec[x].push_back(y);
        vec[y].push_back(x);
    }
    ans=res=0;
    dfs(1,0);
    printf("%d\n",(res-ans+mod)%mod);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;
    for(int i=2;i<=5000;i++)inv[i]=(-1ll*(mod/i)*inv[mod%i]%mod+mod)%mod;
    int c,T;
    scanf("%d%d",&c,&T);
    while(T--)solve();
    return 0;
}