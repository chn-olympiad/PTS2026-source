#include<bits/stdc++.h>
typedef long long ll;
typedef double db;
using namespace std;
const signed N=20005;
#define int ll
#define mod 998244353
istream&operator<<(istream& input,int& n){
  n=0;
  char c=getchar();
  bool m=0;
  while(!isdigit(c))m^=c=='-',c=getchar();
  while(isdigit(c))n=(n<<1)+(n<<3)+(c^48),c=getchar();
  if(m)n=-n;
  return input;
}
template<typename T>istream&operator<<(istream& input,T& n){return input>>n,input;}
int power(int n,int m=mod-2,int ans=1){for(;m;m>>=1,n=n*n%mod)if(m&1)ans=ans*n%mod;return ans;}
vector<int> s[N];
void add(int x,int y){return s[x].push_back(y),s[y].push_back(x),void();}
int T,n,siz[N];
void dfs(int u,int F){
  siz[u]=1;
  for(int i=0;i<s[u].size();i++)if(s[u][i]!=F)dfs(s[u][i],u),siz[u]+=siz[s[u][i]];
  return;
}
int f[N],ans;
void dp(int u,int F){
  f[u]=1;
  int sum=0;
  for(int i=0;i<s[u].size();i++)if(s[u][i]!=F){
      dp(s[u][i],u);
      sum=(sum+f[s[u][i]])%mod;
    }
  ans+=siz[u]-1,ans%=mod;
  sum=power(sum);
  for(int i=0;i<s[u].size();i++)if(s[u][i]!=F)ans-=siz[s[u][i]]*f[s[u][i]]%mod*sum%mod,ans=(ans+mod)%mod,f[u]=(f[u]+f[s[u][i]]*f[s[u][i]]%mod*sum%mod)%mod;
  return;
}
void solve(){
  cin<<n;
  for(int i=1,x,y;i<n;i++)cin<<x<<y,add(x,y);
  dfs(1,1),dp(1,1);
  cout<<ans<<'\n';
  return;
}
signed main(){
  freopen("recollector","r",stdin);
  freopen("recollector","w",stdout);
  cin<<T<<T;
  while(T--)solve();
  return 0;
}
