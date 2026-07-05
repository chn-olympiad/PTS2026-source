#include"perm.h"
#include<cstdio>
#include<vector>
using namespace std; 
int i,w,vr[40000],vl[40000],f[40000],ok[40000],ll,rr;
vector<int> ans;
int root(int x)
{
	if(f[x]==-1)
	return x;
	else
	return f[x]=root(f[x]);
}
void in(int x,int y)
{
	x=root(x);
	y=root(y);
	if(x!=y)
	f[x]=y;
}
void init(int,int){return;}
vector<int> perm(int n)
{
	ans.clear();
	ans.resize(n);
	for(i=0;i<=n;i++)
	{
		ok[i]=0;
		f[i]=-1;
	}
	vr[n-1]=n;
	vl[0]=n;
	for(i=n-2;i>=0;i--)
	{
		vr[i]=query(0,i);
		if(vr[i]==0)
		break;
	}
	w=i+1;
	ans[w]=0;
	in(w,w+1);
	ok[0]=1;
	for(i=w;i>0;i--)
	vl[i]=query(i,n-1);
	for(i=w;i<n-1;i++)
	if(vr[i]!=vr[i+1])
	{
		ans[i+1]=vr[i];
		in(i+1,i+2);
		ok[vr[i]]=1;
	}
	for(i=w;i>0;i--)
	if(vl[i]!=vl[i-1])
	{
		ans[i-1]=vl[i];
		in(i-1,i);
		ok[vl[i]]=1;
	}
	ll=w;
	for(i=0;i<n;i++)
	if(ok[i]==0)
	{
		while(vl[ll]<i)
		ll--;
		rr=root(ll);
		ans[rr]=i;
		in(rr,rr+1);
	}
	return ans;
}
