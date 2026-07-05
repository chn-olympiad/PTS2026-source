#include<bits/stdc++.h>
using namespace std;
const int N=255;
int a[N],b[N];
int n,m;	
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
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);	
  ios::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int c,T;
  c=read();T=read();
  while(T--)
  {
   n=read();m=read();
   int i;
   int ans_a=0,ans_b=0;
   bool bl=0;
   for(i=1;i<=n;i++)
   {
    a[i]=read();
    ans_a^=a[i];
   }
   for(i=1;i<=m;i++)
   {
    b[i]=read();
    ans_b^=b[i];
    if(n==m&&b[i]!=a[i])  bl=1;
   }
   if(m>n||ans_a!=ans_b||bl==1)
   {
    cout<<"No"<<'\n';	
   }
   else  
   {
    cout<<"Yes"<<'\n';
    for(i=1;i<=n-m;i++)
	cout<<1<<" ";
	cout<<'\n';
   }
  }
	
return 0;	
} 
