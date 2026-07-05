#include<bits/stdc++.h>
#define N 2005
using namespace std;
int sub,n,k,f[N],g[N],pre[N];
string s;
// bitset<55>h[2][105][N];
void solve()
{
  cin>>n>>k;
  cin>>s;
  if(sub==1||sub==2||sub==3)
  {
    for(int L=1;L<=15;L++)
    {
      for(int T=0;T<(1<<L);T++)
      {
        int cnt=0;
        bool check=0;
        for(int i=0;i<L;i++)
        {
          string t;
          for(int j=i;j<L;j++)
          {
            t+=((T>>j)&1)+'0';
            if(t<s) cnt++;
            else if(s==t) check=1;
          }
        }
        if(cnt==k&&check)
        {
          for(int i=L-1;i>=0;i--) cout<<((T>>i)&1);
          cout<<"\n";
          return;
        }
      }
    }
    cout<<"Impossible\n";
  }
  if(sub==4||sub==5||sub==6)
  {
    if(n==1) {cout<<"Impossible\n";return;}
    int m=0;
    while(g[m]<=k) m++,g[m]=g[m-1]+min(n-1,m);
    for(int i=0;i<=k;i++) f[i]=1e9;
    for(int i=n;i<=m;i++) f[g[i]]=i,pre[g[i]]=i;
    for(int i=1;i<=k;i++)
    {
      for(int j=1;j<=m&&g[j]<=i;j++)
      {
        int x=f[i-g[j]]+j+1;
        if(x<f[i]) pre[i]=j,f[i]=x;
      }
    }
    // cout<<f[k]<<"\n";
    if(f[k]==1e9) {cout<<"Impossible\n";return;}
    int now=k;
    for(int i=1;i<=pre[now];i++) cout<<0;
    now=now-g[pre[now]];
    while(now)
    {
      cout<<1;
      for(int i=1;i<=pre[now];i++) cout<<0;
      now=now-g[pre[now]];
    }
    cout<<"\n";
    return;
  }
  // if(sub==7||sub==8||sub==9)
  // {
  //   for(int i=0;i<=200;i++) for(int j=0;j<=k;j++) h[0][i][j].reset(),h[1][i][j].reset();
  //   h[0][0][0][0]=1;
  //   for(int i=0;i<=100;i++)
  //   {
  //     for(int j=0;j<=k;j++)
  //     {
  //       for(int l=0;l<=n;l++)
  //       {
  //         if(h[0][i][j][l])
  //         {
  //           if(j+i+1<=k)
  //           {
  //             h[0][i+1][j+i+1][0]=1;
  //             h[0][i+1][j+i+1][l+1]=1;
  //           }
  //           if(l+1==n&&j+n-1<=k) h[1][i+1][j+n-1][l+1]=1;
  //         }
  //         if(h[1][i][j][l])
  //         {
  //           if(j+i+1<=k) h[1][i+1][j+i+1][0]=1;
  //           if(l>=n)
  //           {
  //             if(j+n-1<=k) h[1][i+1][j+n-1][n]=1;
  //           }
  //           else if(l+1==n)
  //           {
  //             if(j+n-1<=k) h[1][i+1][j+n-1][l+1]=1;
  //           }
  //           else
  //           {
  //             if(j+i+1<=k) h[1][i+1][j+i+1][l+1]=1;
  //           }
  //         }
  //         // if(j+i+1<=k) h[0][i+1][j+i+1][0]=h[0][i+1][j+i+1][0]|h[0][i][j][l];
  //         // if(j+i+1<=k) h[1][i+1][j+i+1][0]=h[1][i+1][j+i+1][0]|h[1][i][j][l];
  //         // if(l>=n)
  //         // {
  //         //   if(j+n-1<=k) h[1][i+1][j+n-1][n]=h[1][i+1][j+n-1][n]|h[1][i][j][l];
  //         // }
  //         // else if(l+1==n)
  //         // {
  //         //   // if(i==1&&j==1&&l==1) cout<<1<<" "<<i+1<<" "<<j+n-1<<" "<<l+1<<endl;
  //         //   if(j+n-1<=k) h[1][i+1][j+n-1][l+1]=h[1][i+1][j+n-1][l+1]|h[1][i][j][l]|h[0][i][j][l];
  //         // }
  //         // else
  //         // {
  //         //   if(j+i+1<=k) h[0][i+1][j+i+1][l+1]=h[0][i+1][j+i+1][l+1]|h[0][i][j][l];
  //         //   if(j+i+1<=k) h[1][i+1][j+i+1][l+1]=h[1][i+1][j+i+1][l+1]|h[1][i][j][l];            
  //         //   // if(i==0&&j==0&&l==0) cout<<"[now] "<<0<<" "<<i+1<<" "<<j+i+1<<" "<<l+1<<" "<<h[0][i+1][j+i+1][l+1]<<endl;

  //         // }
  //       }
  //     }
  //   }
  //   for(int i=1;i<=200;i++) for(int j=0;j<=n;j++) if(h[1][i][k][j]) {cout<<i<<"\n";return;}
  //   cout<<"Impossible\n";
  // }
  return;
}
int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0),cout.tie(0);
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  int t;
  cin>>sub>>t;
  while(t--) solve();
  return 0;
}
/*
g++ -o string.exe string.cpp

./string.exe

4 1
5 100
00000

7 1
48 1592
111111111111111111111111111111111111111111111111

*/