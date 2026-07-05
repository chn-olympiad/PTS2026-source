#include<bits/stdc++.h>
#define ll long long
using namespace std;
int a[400],b[400],n,m,zs[400],pd;
void dfs(int x,int lx)
{
    if(n-x<lx)
      return;
    if(lx==0)
    {
      int j=0;zs[m]=zs[0]+n;
      for(int i=1;i<=m;i++)
      {
         j=0;
         while(j<m&&a[zs[j+1]]^a[zs[j]]==b[i+j])
           j++;
         if(j==m)
         {
             pd=i;
             return;
         }
      }
    }
    zs[m-lx]=x;
    dfs(x+1,lx-1);
    if(pd!=0)
      return;
    dfs(x+1,lx);
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t)
    {
        t--;
        cin>>n>>m;a[0]=b[0]=0;
        for(int i=1;i<=n;i++)
        {
          cin>>a[i];
          a[i+n]=a[i];
          a[i]^=a[i-1];
        }
        for(int i=n+1;i<=n+n;i++)
          a[i]^=a[i-1];
        pd=0;
        for(int i=1;i<=m;i++)
        {
            cin>>b[i];
            b[i+m]=b[i];
            pd^=b[i];
        }
        if(pd!=a[n])
        {
          cout<<"No\n";
          continue;
        }
        if(c==3)
        {
          if(a[n]!=b[1])
            cout<<"No\n";
          else
          {
            cout<<"Yes\n";
            for(int i=1;i<n;i++)
              cout<<"1 ";
            cout<<'\n';
          }
        }
        pd=0;
        if(c<3||c>11||(c>=4&&c<=6))
        {
            dfs(0,m);
            if(pd!=0)
            {
              cout<<"Yes\n";
              for(int i=1;i<=n-m;i++)
                cout<<"2 ";
              cout<<'\n';
            }
            else
            {
              cout<<"No\n";
            }
        }
        if(c>=7&&c<=11)
        {
          zs[3]=3;pd=3;
          for(int i=4;i<=n;i++)
            if(a[i]^a[zs[pd]]==b[pd+1])
            {
              pd++;zs[pd]=i;
              if(pd==m)
              {
                  if(a[n]^a[i]!=0)
                    pd=0;
                  break;
              }
            }
          if(pd<m)
            cout<<"No\n";
          else
          {
             cout<<"Yes\n";
             for(int i=1;i<=n-m;i++)
                cout<<"2 ";
              cout<<'\n';
          }
        }
    }
    return 0;
}
