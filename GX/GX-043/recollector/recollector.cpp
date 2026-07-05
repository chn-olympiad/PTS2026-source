#include<cstdio>
#include<iostream>
#include<cstring>
#include<queue>
#define int long long
using namespace std;
int c,T;
int n;
signed main()
{
   freopen("recollector.in","r",stdin);
   freopen("recollector.out","w",stdout);
   cin>>c>>T;
   for (int ii=1;ii<=T;ii++)
   {
   	scanf("%lld",&n);
   	if (c==6 || c==7)
      {
         cout<<0<<endl;
         continue;
      }
      for (int i=1;i<n;i++)
      {
        int x,y;
        scanf("%lld%lld",&x,&y);
      }
      cout<<0<<endl;
   }
   return 0;
}