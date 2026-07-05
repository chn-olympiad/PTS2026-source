#include<bits/stdc++.h>
#define N 100005
using namespace std;
int sub,n,m,rt,rk[N];
vector<int>v[N],p[N];
int fun(int x,int y)
{
  if(x==rt)
  {
    if(y==rt) return 1;
    return 2;
  }
  if(x==y) return 1;
  if(y==rt) return 2;
  return 3;
}
void dfs(int k,int fa)
{
  if(v[k].size()==1&&fa) {p[k].push_back(1);return;}
  for(int now:v[k])
  {
    if(now==fa) continue;
    dfs(now,k);
    for(int i:p[now]) p[k].push_back(i+1);
  }
  return;
}
int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0),cout.tie(0);
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  cin>>sub>>n;
  for(int i=1;i<n;i++)
  {
    int x,y;
    cin>>x>>y;
    v[x].push_back(y);
    v[y].push_back(x);
  }
  if(sub==1)
  {
    for(int i=1;i<=n;i++) if(v[i].size()==n-1) rt=i;
    cin>>m;
    while(m--)
    {
      int s,t,ox,oy,r,ans=0;
      cin>>s>>t>>ox>>oy>>r;
      vector<int>v1,v2;
      if(ox==0) v1.push_back(s);
      else
      {
        if(s==t) v1.push_back(s);
        else if(s==rt||t==rt) v1.push_back(s),v1.push_back(t);
        else v1.push_back(s),v1.push_back(t),v1.push_back(rt);
      }
      if(oy==0) v2.push_back(t);
      else
      {
        if(s==t) v2.push_back(s);
        else if(s==rt||t==rt) v2.push_back(s),v2.push_back(t);
        else v2.push_back(s),v2.push_back(t),v2.push_back(rt);
      }
      for(int i:v1) for(int j:v2) if(fun(i,j)<=r) ans++;
      cout<<ans<<"\n";
    }
    return 0;
  }
  // if(sub==5||sub==6||sub==7||sub==8)
  {
    cin>>m;
    while(m--)
    {
      int s,t,ox,oy,r,ans=0,ok;
      vector<int>tmp;
      cin>>s>>t>>ox>>oy>>r;
      for(int i=1;i<=n;i++) p[i].clear();
      dfs(s,0);
      for(int i=1;i<=n;i++) sort(p[i].begin(),p[i].end(),greater<int>());
      tmp=p[t];
      sort(p+1,p+n+1,greater<vector<int> >());
      // for(int i=1;i<=n;i++)
      // {
      //   cout<<"[rk "<<i<<"] ";
      //   for(int j:p[i]) cout<<j<<" ";
      //   cout<<endl;
      // }
      rk[1]=1;
      for(int i=2;i<=n;i++)
      {
        if(p[i]==p[i-1]) rk[i]=rk[i-1];
        else rk[i]=rk[i-1]+1;
      }
      for(int i=1;i<=n;i++)
      {
        if(p[i]==tmp) {ok=i;break;}
      }
      if(ok<=r) cout<<1<<"\n";
      else cout<<0<<"\n";
    }
  }
  return 0;
}
/*
g++ -o industry.exe industry.cpp

./industry.exe

0
3
1 2
2 3
1
1 3 0 0 2

*/