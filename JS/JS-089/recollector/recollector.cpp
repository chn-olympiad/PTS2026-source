#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int n,c,t,z[10005],val[5005][5005],tmp,ans;
vector<int> g[10005];
int qpow(int a,int b){
  int ret=1;
  while(b){
    if(b%2)ret=ret*a%mod;
    a=a*a%mod;
    b/=2;
  }
  return ret;
}
int d(int a,int b){
  return a*qpow(b,mod-2)%mod;
}
void dfs(int u,int fa){
  int sum=0;
  for(int i=0;i<g[u].size();i++){
    int v=g[u][i];
    if(v==fa)continue;
    dfs(v,u);
    sum+=z[v];
  }
  for(int i=0;i<g[u].size();i++){
    int v=g[u][i];
    if(v==fa)continue;
    int p=d(z[v],sum);
    val[u][v]=p;
    z[u]=(z[u]+p*(z[v]+1)%mod)%mod;
  }
  if(!z[u])z[u]=1;
}
void fd(int u,int fa){
  ans=(ans+tmp)%mod;
  for(int i=0;i<g[u].size();i++){
    int v=g[u][i];
    if(v==fa)continue;
    int lt=(1-val[u][v]+mod)%mod;
    tmp=(tmp+lt)%mod;
    fd(v,u);
    tmp=(tmp-lt+mod)%mod;
  }
}
signed main(){
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  scanf("%lld%lld",&c,&t);
  while(t--){
    scanf("%lld",&n);
    int u,v;
    for(int i=1;i<n;i++){
       scanf("%lld%lld",&u,&v);
       g[u].push_back(v);
       g[v].push_back(u);
    }
    dfs(1,0);
    tmp=0;ans=0;
    fd(1,0);
    printf("%lld\n",ans);
    for(int i=1;i<=n;i++){
        g[i].clear();
        z[i]=0;
        for(int j=1;j<=n;j++)val[i][j]=0;
    }
  }
  return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
