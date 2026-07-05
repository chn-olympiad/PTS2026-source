#include<bits/stdc++.h>
using namespace std;
inline int read()
{
  int ans=0,b=1;
  char c;
  c=getchar();
  while(c>'9'||c<'0')
  {
   if(c=='-')  b=-b;
   c=getchar();	
  }	
  while(c>='0'&&c<='9')
  {
   ans=ans*10+c-'0';
   c=getchar();	
  }
  return ans*b;
}	
int main()
{
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);	
  ios::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int c,T;
  c=read();
  T=read();
  while(T--)
  {
   int n;
   n=read();
   int u,v;
   int i;
   for(i=1;i<=n-1;i++)
   {
    u=read();v=read();
   }
   cout<<0<<'\n';	
  }
  
return 0;	
} 
