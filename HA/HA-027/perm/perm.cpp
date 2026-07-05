#include<bits/stdc++.h>
#include "perm.h"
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
void init(int c,int t)
{
  while(t--)
  {
   int n;
   n=read();
   perm(n); 	
  } 	
}
std::vector<int> perm(int n)
{
  vector<int>v;
  int i;
  i=query(0,n-1);
  for(i=0;i<n;i++)
  v.push_back(i);
  return v;	
}
int query(int l,int r);
