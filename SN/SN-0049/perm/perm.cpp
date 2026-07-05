#include "perm.h"
using namespace std;

void init(int c,int T)
{
	return ;
}

vector<int> perm(int n)
{
	vector<int> a(n+5,0),f(n+5,0),v,ans;
	int x=query(1,n-1),y=query(0,n-2);
	a[0]=x;
	a[n-1]=y;
	f[x]=f[y]=1;
	int l=1,r=n-2,id=0,val=0,las=max(x,y),lasid=0;
	if(x>y)
	{
		r++;
		l++;
		id=n-1;
		lasid=1;
		val=y;
	}
	else
	{
		l--;
		r--;
		id=0;
		lasid=n-2;
		val=x;
	}
	while(1)
	{
		if(l>r)
			break;
		int tem=query(l,r);
		if(tem<val)
		{
			las=val;
			if(lasid>r)
			{
				f[tem]=1;
				a[r+1]=tem;
				l++;
				r++;
				lasid=l-1;
				id=r;
				val=tem;
			}
			else
			{
				f[tem]=1;
				a[l-1]=tem;
				l--;
				r--;
				lasid=r+1;
				id=l;
				val=tem;
			}
		}
		else
		{
			if(tem!=las)
			{
				if(lasid>r)
					a[r+1]=tem;
				else
					a[l-1]=tem;
				f[tem]=1;
				las=tem;
			}
			else
			{
				if(lasid>r)
					v.push_back(r+1);
				else
					v.push_back(l-1);
			}
		}
		if(id==l)
		{
			lasid=r;
			r--;
		}
		else if(id==r)
		{
			lasid=l;
			l++;
		}
	}
	int tem=n-1;
	for(int i=0;i<v.size();i++)
	{
		while(f[tem])
			tem--;
		a[v[i]]=tem;
		f[tem]=1;
	}
	for(int i=0;i<n;i++)
		ans.push_back(a[i]);
	return ans;
}

/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/
