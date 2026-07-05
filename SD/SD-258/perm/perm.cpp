#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=1e5+10;
queue<int>q;
vector<int>a;
int p[N];
void init(int c, int t)
{
	return;
}
std::vector<int> perm(int n)
{
	a.clear();a.resize(n);
	int l=0,r=n-1;
	if(query(0,0))  l=0,r=0;
	else{
	  while(l<r)
	  {
	    int mid=l+r>>1;
	    if(query(l,mid))  r=mid;
	    else l=mid+1;
  	  }	
	}
	p[0]=l;
	while(1)
	{
	  int x=query(l,r);
	  if(x==n)  break;
	  if(query(l,n-1)>x)
	  {
	  	while(r<n)
	  	{
		  r++;
		  int y=query(l,r);
		  if(y>x){
		  	p[x]=r;
		  	for(int i=y-1;i>=x+1;i--)  p[i]=q.front(),q.pop();
		  	break;
		  }
		  q.push(r);
		}
	  }
	  else{
	    while(l>=0)
	    {
	      l--;
	      int y=query(l,r);
		  if(y>x){
		  	p[x]=l;
		  	for(int i=y-1;i>=x+1;i--)  p[i]=q.front(),q.pop();
		  	break;
		  }
		  q.push(l);
		}
	  }
	}
	for(int i=0;i<n;i++)  a[p[i]]=i;
	return a;
}
