#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define IL inline
const int N=255,M=1e6+5;
int a[N],b[N];
struct SOLA{
  int c[N],d[N];
  void solve(){
    int n,m;cin>>n>>m;
    for(int i=1;i<=n;++i)cin>>a[i];
    for(int i=1;i<=m;++i)cin>>b[i];
    for(int s=0;s<(1<<n-m);++s){
      for(int i=1;i<=n;++i)c[i]=a[i];
      for(int cs=0;cs<n-m;++cs){
        int len=n-cs;
        if(s>>cs&1){
          d[1]=c[len-1]^c[len];
          for(int i=2;i<=len-1;++i)d[i]=c[i-1];
        }else{
          for(int i=1;i<=len-2;++i)d[i]=c[i+2];
          d[len-1]=c[1]^c[2];
        }
        for(int i=1;i<=len-1;++i)c[i]=d[i];
        c[len]=0;
      }
      bool flg=1;
      for(int i=1;i<=m;++i)flg&=c[i]==b[i];
      if(flg){
        cout<<"Yes\n";
        for(int i=0;i<n-m;++i){
          cout<<1+(s>>i&1)<<' ';
        }
        cout<<'\n';
        return;
      }
    }
    cout<<"No\n";
  }
}A;
struct SOLB{
  void solve(){
    int n,m,s1=0,s2=0;cin>>n>>m;
    for(int i=1;i<=n;++i)cin>>a[i],s1^=a[i];
    for(int i=1;i<=m;++i)cin>>b[i],s2^=a[i];
    if(s2!=s1){cout<<"No\n";return;}
    cout<<"Yes\n";for(int i=0;i<n-m;++i)cout<<1<<' ';cout<<'\n';
  }
}B;
signed main() {
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  ios::sync_with_stdio(0); cin.tie(0);
  int c, _; cin >> c >> _;
  while (_--) {
    if (c <= 2) A.solve();
    else B.solve();
  }
  return 0;
}