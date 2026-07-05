#include<bits/stdc++.h>
#define int long long
#define mod 998244353
#define N 5005
using namespace std;
int sub,n,ans,f[N][N],g[N],tmp[N],h[N],sz[N],inv[N];
vector<int>v[N];
int Pow(int x,int y)
{
  int res=1;
  while(y)
  {
    if(y&1) res=res*x%mod;
    x=x*x%mod;
    y>>=1;
  }
  return res;
}
void dfs1(int k,int fa)
{
  sz[k]=1;
  if(k!=1&&v[k].size()==1) {f[k][1]=1;return;}
  int cnt=0;
  vector<int>son;
  son.push_back(0);
  for(int now:v[k])
  {
    if(now==fa) continue;
    dfs1(now,k);
    sz[k]+=sz[now];
    son.push_back(now);
    cnt++;
  }

  // for(int i=1;i<=cnt;i++) 
  // {
  //   for(int j=1;j<=n;j++) for(int k=n;k>=j;k--) pre[k]=(pre[k]+pre[k-j]*f[son[i]][j])%mod;
  // }
  // for(int i=1;i<=cnt;i++)
  // {
  //   for(int j=1;j<=n;j++)
  //   {
  //     for(int k=n;k>=j;k--) pre[k]=(pre[k]-pre[k-j]*f[son[i]][j])%mod;
  //     for(int k=0;j+k<=n;k++)
  //     {
  //       int p=pre[k]*f[son[i]][j]%mod*j%mod*Pow(j+k,mod-2)%mod;
  //       g[son[i]]=(g[son[i]]+p)%mod;
  //       f[k][j+1]=(f[k][j+1]+p)%mod;
  //     }
  //     for(int k=n;k>=j;k--) pre[k]=(pre[k]+pre[k-j]*f[son[i]][j])%mod;
  //   }
  // }
  // cout<<"[now] "<<k<<endl;
  for(int i=1;i<=cnt;i++)
  {
    g[0]=1;
    for(int j=1;j<=sz[k];j++) g[j]=0;
    int tot=0;
    for(int j=1;j<=cnt;j++)
    {
      if(i==j) continue;
      tot+=sz[son[j]];
      for(int l=0;l<=sz[son[j]];l++) for(int x=tot;x>=l;x--) tmp[x]=(tmp[x]+g[x-l]*f[son[j]][l])%mod;
      for(int x=0;x<=tot;x++) g[x]=tmp[x],tmp[x]=0;
    }
    
    for(int j=0;j<=sz[son[i]];j++) for(int x=0;j+x<=sz[k];x++)
    {
      int p=g[x]*f[son[i]][j]%mod*j%mod*inv[j+x];
      h[son[i]]=(h[son[i]]+p)%mod;
      f[k][j+1]=(f[k][j+1]+p)%mod;
    }
    // cout<<"[son] "<<son[i]<<" "<<h[son[i]]<<endl;
    // for(int j=0;j<=n;j++) cout<<to(g[j]).first<<"/"<<to(g[j]).second<<" ";
    // cout<<endl;
  }
  return;
}
void solve()
{
  cin>>n;
  ans=0;
  for(int i=0;i<=n;i++) g[i]=h[i]=0,v[i].clear();
  for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) f[i][j]=0;
  for(int i=1;i<n;i++)
  {
    int x,y;
    cin>>x>>y;
    v[x].push_back(y);
    v[y].push_back(x);
  }
  dfs1(1,0);
  // for(int i=1;i<=n;i++) cout<<to(h[i]).first<<"/"<<to(h[i]).second<<" ";
  // cout<<endl;
  for(int i=2;i<=n;i++) ans=(ans+sz[i]*(mod+1-h[i]))%mod;
  cout<<ans<<"\n";
  // cout<<to(ans).first<<" "<<to(ans).second<<endl;
  // cout<<to(549034400).first<<" "<<to(549034400).second<<endl;
  return;
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  for(int i=1;i<N;i++) inv[i]=Pow(i,mod-2);
  int t;
  cin>>sub>>t;
  while(t--) solve();
	return 0;
}
/*
g++ -o recollector.exe recollector.cpp
time ./recollector.exe

0 1
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

0 1
5
1 2
2 3
3 4
4 5
for(int i=1;i<=n;i++) for(int j=n;j>=1;j--) for(int k=1;k<=n;k++) g[j]=g[j]*f[i][k]
*/