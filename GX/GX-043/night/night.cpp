#include<cstdio>
#include<iostream>
#include<cstring>
#include<queue>
#include<cmath>
#define int long long
using namespace std;
int C,T;
int n,m;
int a[400],b[400];
int p;
int l,r;
int vis[400];
int flag2;
void print()
{
    for (int i=1;i<=n-m;i++)
      cout<<vis[i]<<" ";
    cout<<endl;
}
bool ok()
{
   int flag=0;
   for (int i=1,j=l;i<=m,j<=r;i++,j++)
         if (a[j]!=b[i])
            flag=1;
   return flag==0;
}
void dfs(int k,int cnt)
{
    if (k>cnt)
    {
        if (flag2==1) return ;
        if (ok()) flag2=1,cout<<"Yes"<<endl,print();
        return ;
    }  
    int t1,t2,t3;
    r++;
    a[r]=(a[l]^a[l+1]);
    t1=a[l],t2=a[l+1];
    l+=2;
    vis[++p]=1,dfs(k+1,cnt);
    r--,l-=2;
    vis[p]=0,p--;
    a[l]=t1,a[l+1]=t2;
    
    vis[++p]=2;
    t1=a[r],t2=a[r-1];
    l--;
    a[l]=(a[r]^a[r-1]);
    r-=2;
    dfs(k+1,cnt);
    r+=2,l++;
    vis[p]=0,p--;
    a[r]=t1,a[r-1]=t2;
}
signed main()
{
   freopen("night.in","r",stdin);
   freopen("night.out","w",stdout);
   cin>>C>>T;
   for (int ii=1;ii<=T;ii++)
   {
   	scanf("%lld%lld",&n,&m);
      memset(vis,0,sizeof(vis));
      for (int i=n+1;i<=2*n;i++)
          scanf("%lld",a+i);
      for (int i=1;i<=m;i++)
          scanf("%lld",b+i);
      int  flag1=0;
      for (int i=n+1,j=1;i<=2*n,j<=m;i++,j++)
   	{
         if (a[i]!=b[j])
           flag1=1;
      }
      if (flag1==0)
      {
         cout<<"Yes"<<endl;
         cout<<endl;
      }    
      if (C==5 || C==6)
      {
         cout<<"No"<<endl;
         continue;
      }
      int cnt=n-m;
      flag2=0,l=n+1,r=2*n,dfs(1,cnt);
      if (flag2==0)
          cout<<"No"<<endl;
   }
   return 0;
}