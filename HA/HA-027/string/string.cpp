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
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);	
  ios::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
	
return 0;	
} 
