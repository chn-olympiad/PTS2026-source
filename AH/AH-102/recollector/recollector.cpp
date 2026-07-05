#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int mod=998244353;
int tid,t,n;
ll dep[5005],sum[5005],sz[5005],cnts[5005],anss;
vector<ll> f[5005],ans[5005],f1[5005],f2,f3[5005];
vector<int> g[5005];
ll power(ll x,ll k){
    if(k==0) return 1;
    if(k==1) return x;
    if(k%2){
        ll y=power(x,k/2);
        return y*y%mod*x%mod;
    }
    else{
        ll y=power(x,k/2);
        return y*y%mod;
    }
}
void dfs(int x,int fa){
    int l=g[x].size();
    sz[x]=1;
    if(l==1&&x>1){
        f[x].resize(1,0);
        f[x][1]=1;
        dep[x]=1;
        return;
    }
    for(int y:g[x]){
        if(y==fa) continue;
        dfs(y,x);
        sz[x]+=sz[y];
        dep[x]=max(dep[x],dep[y]+1);
    }
    memset(sum,0,sizeof(sum));
    f1[l].resize(1,0);
    f1[l][0]=1;
    sum[l]=0;
    for(int i=l-1;i>=0;i--){
        if(g[x][i]==fa){
            sum[i]=sum[i+1];
            f1[i].resize(sum[i]+1);
            for(int j=0;j<=sum[i];j++){
                f1[i][j]=f1[i+1][j];
            }
            continue;
        }
        int y=g[x][i];
        f1[i].resize(sum[i+1]+dep[y]+1);
        for(int j=0;j<=sum[i+1]+dep[y];j++){
            f1[i][j]=0;
        }
        for(int j=0;j<=sum[i+1];j++){
            for(int k=0;k<=dep[y];k++){
                f1[i][j+k]=(f1[i][j+k]+f1[i+1][j]*f[y][k])%mod;
            }
        }
        sum[i]=sum[i+1]+dep[y];
    }
    f3[0].resize(1,0);
    f3[0][0]=1;
    int cntt=0;
    f[x].resize(dep[x]+1,0);
    for(int i=0;i<=dep[x];i++){
        f[x][i]=0;
    }
    for(int i=0;i<l;i++){
        int y=g[x][i];
        if(y==fa){
            f3[i+1].resize(cntt+1);
            for(int j=0;j<=cntt;j++){
                f3[i+1][j]=f3[i][j];
            }
            continue;
        }
        f2.resize(cntt+sum[i+1]+1);
        for(int j=0;j<=cntt+sum[i+1];j++){
            f2[j]=0;
        }
        for(int j=0;j<=cntt;j++){
            for(int k=0;k<=sum[i+1];k++){
                f2[j+k]=(f2[j+k]+f3[i][j]*f1[i+1][k])%mod;
            }
        }
        ans[y].resize(dep[y]+1);
        for(int j=0;j<=dep[y];j++){
            ans[y][j]=0;
            for(int k=0;k<=sum[i+1]+cntt;k++){
                ans[y][j]=(ans[y][j]+f[y][j]*j%mod*power(j+k,mod-2)%mod*f2[k])%mod;
            }
            cnts[y]=(cnts[y]+ans[y][j])%mod;
            f[x][j+1]=(f[x][j+1]+ans[y][j])%mod;
        }
        f3[i+1].resize(cntt+dep[y]+1);
        for(int j=0;j<=cntt+dep[y];j++){
            f3[i+1][j]=0;
        }
        for(int j=0;j<=cntt;j++){
            for(int k=0;k<=dep[y];k++){
                f3[i+1][j+k]=(f3[i+1][j+k]+f3[i][j]*f[y][k])%mod;
            }
        }
        cntt+=dep[y];
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>tid>>t;
    while(t--){
        memset(dep,0,sizeof(dep));
        memset(sz,0,sizeof(sz));
        memset(cnts,0,sizeof(cnts));
        anss=0;
        cin>>n;
        for(int i=1;i<=n;i++){
            g[i].clear();
        }
        for(int i=1;i<n;i++){
            int x,y;
            scanf("%d%d",&x,&y);
            g[x].push_back(y);
            g[y].push_back(x);
        }
        dfs(1,0);
        for(int i=2;i<=n;i++){
            anss=(anss+(1-cnts[i]+mod)*sz[i])%mod;
        }
        printf("%lld\n",anss);
    }
    return 0;
}
/*
F[i][j]表示第i个节点下重链总和为j且都不选的概率

f[x][i]=seg y f[y][i]*F[x][sum]

f[i][j][k]表示
*/