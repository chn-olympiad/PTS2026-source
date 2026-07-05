#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5000;
const ll mod=998244353;
int c,t,n,u,v;
vector<int>qp[N+5];
ll ny[N+5],dp[N+5][N+5],siz[N+5],ans[N+5],rt[N+5],nn[N+5],mmi[N+5];
ll inline ksm(ll x,ll y){
  if(x==0)return 0;
  ll ans=1;
  while(y){
  if(y&1)ans=(ans*x)%mod;
  x=(x*x)%mod;
  y>>=1;
  }
  return ans;
}
void inline init(){
  cin>>n;
  for(int i=1;i<=n;i++)siz[i]=0,qp[i].clear(),ans[i]=0,rt[i]=0;
  memset(dp,0,sizeof(dp));
  memset(nn,0,sizeof(nn));
  memset(mmi,0,sizeof(mmi));
  for(int i=1;i<n;i++){
  cin>>u>>v;
  qp[u].emplace_back(v);
  qp[v].emplace_back(u);
  }
}
void inline add(ll &x,ll y){
  while(x+y>=mod){y-=mod;}x+=y;
}
void inline del(ll *f,int x,int y){
   int mi=mmi[y];
   for(int i=mi;i<=mi+siz[x]-siz[y];i++){
   ll nw=dp[x][i];
   for(int j=min((ll)i,siz[y]);j>=mi+1;j--)
   add(nw,mod-f[i-j]*dp[y][j]%mod);
   f[i-mi]=nw*nn[y]%mod;
   }
}
void inline merge(ll *f,int x,int y){
  for(int j=0;j<=siz[x];j++)
  for(int k=1;k<=siz[y];k++)
  add(f[j+k],dp[x][j]*dp[y][k]%mod);
}
void inline dfs(int x,int y){
  int op=0;
  ll f[N+5],g[N+5];memset(f,0,sizeof(f));memset(g,0,sizeof(g));f[0]=1;
  for(int i:qp[x]){
  if(i==y)continue;op=1;
  dfs(i,x);
  for(int j=0;j<=siz[x];j++)
  {dp[x][j]=f[j];f[j]=0;}
  
  merge(f,x,i);
  
  siz[x]+=siz[i];
  }
 // cout<<"???"<<x<<" "<<dp[x][0]<<endl;
  for(int j=0;j<=siz[x];j++)
  {dp[x][j]=f[j];f[j]=0;}
  
  for(int i:qp[x]){
  if(i==y)continue;
  for(int j=0;j<=siz[x]-siz[i];j++)f[j]=0;
//  cout<<"qwq"<<x<<" "<<i<<" "<<siz[i]<<" "<<siz[x]-siz[i]%mod<<"\n";
  del(f,x,i);
 // for(int j=0;j<=siz[x]-siz[i];j++)cout<<f[j]<<" ";
 // cout<<"\n";
 // for(int j=0;j<=siz[x];j++)cout<<dp[x][j]<<" ";
//  cout<<"\n";
  
  for(int j=1;j<=siz[i];j++)
  for(int k=0;k<=siz[x]-siz[i];k++)
  {
  ll n1=dp[i][j]*f[k]%mod*ny[j+k]%mod;
  add(ans[i],n1*k%mod);
  add(g[j+1],n1*j%mod);
  }
  }
  if(!op)dp[x][1]=1,nn[x]=1,siz[x]=1,mmi[x]=1;
  else{
  int qwq=0;siz[x]++;
  for(int j=1;j<=siz[x];j++){dp[x][j]=g[j];
  if(dp[x][j]!=0&&qwq==0)qwq=1,nn[x]=ksm(dp[x][j],mod-2),mmi[x]=j;}
  while(siz[x]&&dp[x][siz[x]]==0)siz[x]--;
  }
 // cout<<x<<" "<<siz[x]<<":\n";
 // for(int j=1;j<=siz[x];j++)cout<<j<<" "<<dp[x][j]<<"\n";
}
void inline gans(int x,int y){
  rt[x]=(ans[x]+rt[y])%mod;
  for(int i:qp[x])if(i!=y)gans(i,x);
}
int main(){
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  ios::sync_with_stdio(false);cin.tie(0);
  for(int i=1;i<=N;i++)ny[i]=ksm(i,mod-2);
  cin>>c>>t;
  while(t--){
  init();
  dfs(1,1);
  gans(1,1);
  ll tot=0;
  for(int i=1;i<=n;i++){(tot+=rt[i])%=mod;}//cout<<"i&rt&ans:"<<i<<" "<<rt[i]<<" "<<ans[i]<<"\n";}
  cout<<tot<<"\n";
  }
}
