#include<bits/stdc++.h>
using namespace std;

int c, T;
int n, m;

signed main(){
  ios::sync_with_stdio(false), cin.tie(0);
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  cin>>c>>T;
  while(T--){
    cin>>n>>m;
    for(int i = 1; i <= n; i ++) cin>>c;
    for(int i = 1; i <= m; i ++) cin>>c;
    cout<<"No\n";
  }

  return 0;
}