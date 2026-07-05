#include <bits/stdc++.h>

using namespace std;
using ll=long long;

const int kMaxN=3100,inf=1e9;

int C,t,n,k,dp[kMaxN],S,w[kMaxN],d[kMaxN];
string s;

int main(){
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  ios::sync_with_stdio(0),cin.tie(0);
  for(cin>>C>>t;t--;){
    cin>>n>>k>>s;
    if(4<=C&&C<=6){
      if(n==1){
        cout<<"Impossible\n";
        continue;
      }
      fill(dp,dp+k+1,2e9);
      S=0;
      for(int i=1;S+=min(n-1,i),S<=k;i++){
        d[S]=i;
      }
      S=n*(n-1)/2;
      for(int i=n;S+=n-1,S<=k;i++){
        dp[S]=i,w[S]=S;
      }
      for(int i=1;i<=k;i++){
        S=0;
        for(int j=1;S+=min(j,n-1),S<=i;j++){
          dp[i-S]+1+j<dp[i]&&(dp[i]=dp[i-S]+1+j,w[i]=S);
        }
      }
      if(dp[k]<=inf){
        for(;k;){
          cout<<string(d[w[k]],'0'),k-=w[k],k&&(cout<<'1',0);
        }
        cout<<'\n';
      }else{
        cout<<"Impossible\n";
      }
    }else{

    }
  }
  return 0;
}