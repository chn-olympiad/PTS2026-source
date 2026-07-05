#include "perm.h"
void init(int c, int t){return;}
std::vector<int> perm(int n)
{
	int lst=n,a[30003],vis[30003],b[30003],id=n-1;
	std::vector<int> g;
	for(int i=0;i<=n;i++) a[i]=-1,b[i]=vis[i]=0;
	for(int i=1;i<n;i++)
	{
		int x=query(i,n-1);
		if(x<lst) a[i-1]=x,lst=x,vis[x]=1;
		else b[i-1]=lst;
		if(x==0){id=i-1;break;}
	}
	lst=n;
	for(int i=n-2;i>=id;i--)
	{
		int x=query(0,i);
		if(x<lst) a[i+1]=x,lst=x,vis[x]=1;
		else b[i+1]=lst;
	}
	int now=n-1,l=0,r=n-1;
	while(l<=r)
	{
		while(l<n&&a[l]!=-1) l++;
		while(r>=0&&a[r]!=-1) r--;
		if(l>r) break;
		while(vis[now]) now--;
		if(b[l]>b[r]) a[l]=now;
		else a[r]=now;
		now--;
	}
	for(int i=0;i<n;i++) g.push_back(a[i]);
	return g;
}
