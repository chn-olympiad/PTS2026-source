#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int t,n,ans,pinv[5005],sz[5005],maxd[5005],f[5005][5005],g[5005][5005],h[5005];
vector<int>e[5005];
template<typename T>T qpow(T a,T b,T n,T ans=1){
  for(a%=n;b;b>>=1)b&1&&(ans=1ll*ans*a%mod),a=1ll*a*a%mod;
  return ans;
}
template<typename T>T inv(T a,T b){
  return qpow(a,b-2,b);
}
void polymul(int n,int f[],int m,int g[]){
  for(int i=0;i<=n;i++)h[i]=0;
  for(int i=0;i<=n-m;i++)for(int j=1;j<=m;j++)h[i+j]=(h[i+j]+1ll*f[i]*g[j])%mod;
  for(int i=0;i<=n;i++)f[i]=h[i];
}
void polydiv(int n,int f[],int m,int g[]){
  int pos=0;
  while(!g[pos])pos++;
  for(int i=0;i<=n;i++)f[i]=i+pos>n?0:f[i+pos];
  for(int i=0,c=inv(g[pos],mod);i<=n-m;i++){
    for(int j=1;j<=min(m-pos,i);j++)f[i]=(f[i]-1ll*f[i-j]*g[pos+j]%mod+mod)%mod;
    f[i]=1ll*f[i]*c%mod;
  }
}
void dfs(int pos,int fa){
  sz[pos]=maxd[pos]=1;
  if(fa)e[pos].erase(find(e[pos].begin(),e[pos].end(),fa));
  if(e[pos].empty()){
    f[pos][1]=1;
    return;
  }
  int sum=0;
  g[pos][0]=1;
  for(int i=0;i<e[pos].size();i++){
    int v=e[pos][i];
    dfs(v,pos),sz[pos]+=sz[v],maxd[pos]=max(maxd[pos],maxd[v]+1),sum+=maxd[v],polymul(sum,g[pos],maxd[v],f[v]);
  }
  for(int i=0;i<e[pos].size();i++){
    int v=e[pos][i];
    for(int j=0;j<=sum;j++)h[j]=g[pos][j];
    polydiv(sum,h,maxd[v],f[v]);
    int p=0;
    for(int j=1;j<=maxd[v];j++){
      int now=0;
      for(int k=0;k<=sum-maxd[v];k++)now=(now+1ll*f[v][j]*h[k]%mod*j%mod*pinv[j+k])%mod;
      p=(p+now)%mod,f[pos][j+1]=(f[pos][j+1]+now)%mod;
    }
    ans=(ans+1ll*sz[v]*(mod+1-p))%mod;
  }
}
int main(){
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  pinv[0]=pinv[1]=1;
  for(int i=2;i<=5000;i++)pinv[i]=1ll*pinv[mod%i]*(mod-mod/i)%mod;
  cin>>t>>t;
  while(t--){
    cin>>n;
    for(int i=1,u,v;i<n;i++)cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
    dfs(1,0);
    cout<<ans<<'\n',ans=0,memset(f,0,sizeof(f)),memset(g,0,sizeof(g));
    for(int i=1;i<=n;i++)e[i].clear();
  }
  return 0;
}
