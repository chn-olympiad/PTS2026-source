#include<bits/stdc++.h>
#include "starmap.h"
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
void init(int c, int t);
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v);
void report(int c);
