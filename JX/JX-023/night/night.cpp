#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,m,a[1000005],b[1000005];
bool dfs(deque<int> deq){
  return 0;
}
void solve(){
  cin>>n>>m;
  int p=0;
  for (int i=1;i<=n;i++){
    cin>>a[i];
    p^=a[i];
  }
  int q=0;
  for (int i=1;i<=m;i++){
    cin>>b[i];
    q^=b[i];
  }
  if (p!=q){
    cout<<"No\n";
    return;
  }
  if (m==1){
    cout<<"Yes\n";
    for (int i=1;i<=n-m;i++){
      cout<<1<<" ";
    }
    return;
  }
  deque<int> v;
  for (int i=1;i<=n;i++){
    v.push_back(a[i]);
  }
  if (!dfs(v)){
    cout<<"No\n";
  }
}
signed main(){
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  int c,t;cin>>c>>t;
  while (t--){
    solve();
  }
  return 0;
}
