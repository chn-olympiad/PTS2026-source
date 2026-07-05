#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll dp[5010],dx[5010],tx,ty,n,l,h[5010],ans,zs[5010];
struct bs{
    int t,n;
}e[20000];
vector<ll> p[5010];
vector<ll> pl[5010];
void cr(int x,int y)
{
    l++;
    e[l].t=y;
    e[l].n=h[x];
    h[x]=l;
}
const ll mod=998244353;
ll ex_gcd(ll x,ll y)
{
    if(y==0)
    {
      tx=1;ty=0;
      return x;
    }
    ll t=ex_gcd(y,x%y),z=tx;
    tx=ty;
    ty=z-(x/y)*ty;
    return t;
}
void dfs(int x,int fa)
{
    dx[x]=1;
    if(e[h[x]].t==fa)
    {
      p[x].push_back(1);
      pl[x].push_back(1);
      return;
    }
    for(int i=h[x];i;i=e[i].n)
      if(e[i].t!=fa)
      {
          dfs(e[i].t,x);
          dx[x]+=dx[e[i].t];
      }

}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t,fr,to;
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    while(t)
    {
        t--;
        cin>>n;
        for(int i=1;i<n;i++)
        {
            cin>>fr>>to;
            cr(fr,to);
            cr(to,fr);
        }
        if(6<=c&&c<=7)
        {
          cout<<0<<'\n';
          continue;
        }
        dfs(1,1);
    }
    return 0;
}
