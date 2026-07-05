#include "perm.h"
int min(int x,int y){return x<y?x:y;}
void init(int c, int t){return;}
std::vector<int> perm(int n)
{
	std::vector <int> a;
	for(int i=0;i<n;i++) a.push_back(-1);
	int min1=n+1,l=0,r=n-1,p=query(1,n-1),q=query(0,n-2),ss=n-1;
	std::vector <int> bz;
	for(int i=0;i<n;i++) bz.push_back(0);
	while(l<r)
	{
		if(a[l]==-1&&p<min1) a[l]=p,bz[p]=1;
		if(a[r]==-1&&q<min1) a[r]=q,bz[q]=1;
		while(bz[ss]==1&&ss>=0) ss--;
		if(p==min1&&a[l]==-1) a[l]=ss,bz[ss]=1;
		while(bz[ss]==1&&ss>=0) ss--;
		if(q==min1&&a[r]==-1) a[r]=ss,bz[ss]=1;
		if(l+1==r) break;
		if(p<=q)
		{
			min1=min(min1,q);
			r--;
			q=query(l,r-1);
		}
		else
		{
			min1=min(min1,p);
			l++;
			p=query(l+1,r);
		}
	}
	return a;
}
