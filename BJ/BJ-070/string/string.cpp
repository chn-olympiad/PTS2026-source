#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define IL inline
struct SolA {
  void solve() {
    int n, k; cin >> n >> k;
    string s; cin >> s;
    for(int len=n;len<=15;++len){
      for(int z=0;z<(1<<len);++z){
        string t;
        for(int i=0;i<len;++i)t+=char('0'+(z>>i&1));
        bool flg=0;
        for(int i=0;i+n-1<len;++i)flg|=t.substr(i,n)==s;
        if(!flg)continue;
        int cnt=0;
        for(int i=0;i<len;++i){
          string x;
          for(int j=i;j<len;++j){
            x+=t[j],cnt+=x<s;
          }
        }
        if(cnt==k){cout<<t<<'\n';return;}
      }
    }
    cout<<"Impossible\n";
  }
} A;
struct SolB{
  int n;
  int cal(int len){
    if(len<=n-1)return len*(len+1)/2;
    return (n-1)*len-(n-2)*(n-1)/2;
  }
  void solve(){
    int k;string s,t;cin>>n>>k>>s; 
    if(k<cal(n)){cout<<"Impossible\n";return;}
    while(k>0){
      int len,lenl=t.size()==0?n:1;
      for(int len=lenl;;++len){
        if(cal(len+1)>k){
          for(int i=0;i<len;++i)t+='0';
          k-=cal(len);
          if(k>0)t+='1';
          break;
        }
      }
    }
    cout<<t<<'\n';
  }
}B;
struct SOLC{
  bool f[55][55][5000],ans[10005];
  int fr[55][55][5000];
  void solve(){
    int n,k;string s;cin>>n>>k>>s;
    memset(ans,0,sizeof ans);
    for(int len=n;len<=5*n;++len){
      int k1=len*(len+1)/2-k;
      f[0][0][0]=1;
      for(int i=1;i<=len-n+1;++i){
        for(int j=0;j<=i;++j){
          int val=len-i+1;
          for(int p=val;p<=k;++p){
            //i-1/<i-k+1
            for(int l=max(0,i-k);i>=0;--i){
              if(f[i-1][l][p-val]){f[i][j][p]=1;fr[i][j][p]=l;break;}
            }
            if(f[i-1][i-1][p-val]){f[i][j][p]=1;fr[i][j][p]=i-1;}
          }
        }
      }
      for(int i=0;i<=len;++i)for(int j=0;j<=len;++j)for(int p=0;p<=k1;++p)f[i][j][p]=0;
      bool flg=0;for(int i=0;i<=n;++i)flg|=f[len][i][k1]==1;if(!flg)continue;
      vector<int> v;int pos,now=k1;for(int i=0;i<=n;++i)if(f[len][i][k])pos=i;v.push_back(pos);
      while(now)now-=len-pos+1,v.push_back(pos=fr[pos][pos][now]);for(int x:v)for(int i=x-n+1;i<=x;++i)ans[i]=1;
      for(int i=1;i<=len;++i)cout<<ans[i];cout<<'\n';return;
    }
    cout<<"Impossible\n";
  }
}C;
signed main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(0); cin.tie(0);
  int c, _; cin >> c >> _;
  while (_--) {
    if (c <= 3) A.solve();
    else if(c<=6)B.solve();
    else if(c<=9)C.solve();
    else cout<<"Impossible\n";
  }
  return 0;
}