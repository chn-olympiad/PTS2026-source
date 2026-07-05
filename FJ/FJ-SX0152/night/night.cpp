#include<bits/stdc++.h>
#define N 255
using namespace std;
int sub,n,m,a[N],b[N],op[N];
bool ok;
void dfs(int k,vector<int>v)
{
  // cout<<"[now] "<<k<<" "<<n-m+1<<endl;
  // for(int now:v) cout<<now<<" ";
  // cout<<endl;
  if(ok) return;
  if(k==n-m+1)
  {
    bool check=1;
    for(int i=0;i<m;i++) if(v[i]!=b[i+1]) check=0;
    if(check)
    {
      cout<<"Yes\n";
      for(int i=1;i<=n-m;i++) cout<<op[i]<<" ";
      cout<<"\n";
      ok=1;
    }
    return;
  }
  vector<int>tmp=v;
  tmp.push_back(tmp[0]^tmp[1]);
  tmp.erase(tmp.begin());
  tmp.erase(tmp.begin());
  op[k]=1;
  dfs(k+1,tmp);
  tmp=v;
  tmp.insert(tmp.begin(),tmp[tmp.size()-1]^tmp[tmp.size()-2]);
  tmp.pop_back();
  tmp.pop_back();
  op[k]=2;
  dfs(k+1,tmp);
  return;
}
void solve()
{
  cin>>n>>m;
  for(int i=1;i<=n;i++) cin>>a[i];
  for(int i=1;i<=m;i++) cin>>b[i];
  if(sub==1||sub==2)
  {
    vector<int>v;
    for(int i=1;i<=n;i++) v.push_back(a[i]);
    ok=0;
    dfs(1,v);
    if(!ok) cout<<"No\n";
  }
  if(sub==3)
  {
    int res=0;
    for(int i=1;i<=n;i++) res^=a[i];
    if(res!=b[1]) {cout<<"No\n";return;}
    cout<<"Yes\n";
    for(int i=1;i<n;i++) cout<<1<<" ";
    cout<<"\n";
  }
  return;
}
int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0),cout.tie(0);
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  int t;
  cin>>sub>>t;
  while(t--) solve();
  return 0;
}
/*
g++ -o night.exe night.cpp

./night.exe

./checker ./night2.in ./night2.out

1 1
3 2
3 4 2
6 3

*/