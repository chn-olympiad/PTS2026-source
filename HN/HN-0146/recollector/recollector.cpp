#include <bits/stdc++.h>

using namespace std;
using ll=long long;

const int kMaxN=5100,mod=998244353;

int t,n,s[kMaxN],dp[kMaxN][kMaxN],DP[kMaxN][kMaxN],m[kMaxN],T[kMaxN],O,mi[kMaxN],S[kMaxN],ans,MI[kMaxN];
vector<int>e[kMaxN];
ll I[kMaxN],Z,a;

ll P(ll a,int b,ll ans=1){
  for(int i=1;i<=b;i<<=1,a=a*a%mod){
    i&b&&(ans=ans*a%mod);
  }
  return ans;
}

void dfs(int x,int f){
  DP[x][0]=S[x]=1,s[x]=m[x]=MI[x]=0;
  for(int i:e[x]){
    if(i!=f){
      dfs(i,x),m[x]=max(m[x],m[i]),S[x]+=S[i];
      for(int j=s[x];j>=MI[x];j--){
        for(int k=mi[i];k<=m[i];k++){
          DP[x][j+k]=(DP[x][j+k]+1ll*DP[x][j]*dp[i][k])%mod;
        }
        DP[x][j]=0;
      }
      s[x]+=m[i],MI[x]+=mi[i];
    }
  }
  for(int i:e[x]){
    if(i!=f){
      Z=P(dp[i][mi[i]],mod-2);
      fill(T,T+MI[x]-mi[i],0);
      for(int j=MI[x];j<=s[x]-m[i]+mi[i];j++){
        O=DP[x][j];
        for(int k=mi[i]+1;k<=j&&k<=m[i];k++){
          O-=1ll*T[j-k]*dp[i][k]%mod,O<0&&(O+=mod);
        }
        T[j-mi[i]]=O*Z%mod;
      }
      for(int j=MI[x]-mi[i];j<=s[x]-m[i];j++){
        for(int k=mi[i];k<=m[i];k++){
          a=1ll*T[j]*dp[i][k]%mod*I[j+k]%mod*k%mod;
          dp[x][k+1]+=a,dp[x][k+1]>=mod&&(dp[x][k+1]-=mod);
          ans=(ans+a*(S[x]-1-S[i]))%mod;
        }
      }
    }
  }
  m[x]++,mi[x]=0;
  if(int(f>0)==int(e[x].size())){
    dp[x][1]=1;
  }
  for(;mi[x]<=m[x]&&!dp[x][mi[x]];mi[x]++);
}

int main(){
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  ios::sync_with_stdio(0),cin.tie(0);
  for(int i=1;i<kMaxN;i++){
    I[i]=P(i,mod-2);
  }
  for(cin>>t,cin>>t;t--;){
    cin>>n,ans=0;
    for(int i=1,u,v;i<n;i++){
      cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
    }
    dfs(1,0);
    cout<<ans<<'\n';
    for(int i=1;i<=n;i++){
      fill(dp[i],dp[i]+m[i]+1,0),fill(DP[i],DP[i]+s[i]+1,0);
    }
    fill(e,e+n+1,vector<int>());
  }
  return 0;
}