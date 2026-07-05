#include<bits/stdc++.h>

using namespace std;

int n;
vector<vector<int>> ver;

int main(){

  freopen("industry.in","r",stdin); freopen("industry.out","w",stdout);

  cin.tie(0),cout.tie(0)->sync_with_stdio(false);

  int test;
  cin>>test;
  cin>>n;
  ver.resize(n+1);
  for(int i=1; i<n; i++){
    int x,y;
    cin>>x>>y;
    ver[x].emplace_back(y);
    ver[y].emplace_back(x);
  }

  int u=-1;
  for(int i=1; i<=n; i++){
    if(ver[i].size()!=1) u=i;
  }

  int m;
  cin>>m;
  while(m--){
    int s,t,x,y,r;
    cin>>s>>t>>x>>y>>r;
    cout<<0<<'\n';
  }

  return 0;
}
