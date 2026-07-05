#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int N=5e3+5,mod=998244353;
int c,T,n,son[N],dp[N][N],p[N][N],s[N][N],siz[N],inv[N],ans;
vector<int>ve[N];
void clear(){ 
  ans=0;
  for(int i=0;i<=n;i++){
    ve[i].clear();
    for(int j=0;j<=n;j++) dp[i][j]=0,s[i][j]=0,p[i][j]=0;
  }
  return ;
}
void add(int &x,int y){
  x+=y;
  if(x>=mod) x-=mod;
  if(x<0) x+=mod;
  return ;
}
void dfs(int x,int fa){ 
  for(auto y:ve[x]){
    if(y!=fa) dfs(y,x);
  }
  int cnt=0;
  for(auto y:ve[x]){
    if(y!=fa) son[++cnt]=y;
  }
  if(!cnt){ dp[x][1]=1,siz[x]=1; return ; }
  son[cnt+1]=0;
  int sz=0;
  p[0][0]=1;
  for(int t=1;t<=cnt;t++){
    int y=son[t],pre=son[t-1]; 
    for(int i=0;i<=sz;i++){
      for(int j=1;j<=siz[y];j++){
        add(p[y][i+j],1ll*p[pre][i]*dp[y][j]%mod);
      }
    } 
    sz+=siz[y];
  }
  s[0][0]=1;
  sz=0;
  for(int t=cnt;t>=1;t--){
    int y=son[t],suf=son[t+1];
    for(int i=0;i<=sz;i++){
      for(int j=1;j<=siz[y];j++){
        add(s[y][i+j],1ll*s[suf][i]*dp[y][j]%mod);
      }
    } 
    sz+=siz[y];
  }
  siz[x]=sz+1;
  for(int t=1;t<=cnt;t++){
    int y=son[t],pre=son[t-1],suf=son[t+1];
    for(int i=cnt-1;i<=sz-siz[y];i++){
      int sum=0;
      for(int j=0;j<=i;j++){
        add(sum,1ll*p[pre][j]*s[suf][i-j]%mod);
      } 
      for(int j=1;j<=siz[y];j++){ 
        int ttp=1ll*sum*dp[y][j]%mod;
        int v=1ll*j*inv[i+j]%mod*ttp%mod;
        add(dp[x][j+1],v);  
        add(ans,1ll*v*siz[y]%mod*-1);
        add(ans,1ll*ttp*siz[y]%mod);
      }
    }
  }
  return ;
}
void solve(){
  cin>>n;
  clear();
  for(int i=1;i<n;i++){
    int u,v;cin>>u>>v;
    ve[u].pb(v),ve[v].pb(u);
  }
  dfs(1,0); 
  cout<<ans<<'\n';
  return ;
}
int ksm(int a,int b){
  int ans=1;
  while(b){
    if(b&1) ans=1ll*ans*a%mod;
    a=1ll*a*a%mod;
    b>>=1;
  }
  return ans;
}
int main(){
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
  cin>>c>>T; 
  inv[0]=1;
  for(int i=1;i<=N-5;i++) inv[i]=ksm(i,mod-2);
  while(T--) solve();
  return 0;
}