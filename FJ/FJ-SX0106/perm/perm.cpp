#include<bits/stdc++.h>//std:://qie huan build
#include "perm.h"
using namespace std;
const int N=3e4+11;
int dan[N],minn,maxx;
priority_queue<int> q;
int check(int y,int x,int opt,int n)
{
	if((minn==0 && opt==0) || (maxx==n-1 && opt==1))
		return -1;
	// cout<<"--- "<<y<<' '<<x<<' '<<opt<<endl;
	int mid,dan,l,r;
	if(opt==0)
	{
		dan=0;
		l=0,r=y;
		// if(query(l,y)<x)
			// printf("wa\n");
		if(query(l,y)<=x)
			return -1;
		while(l<=r)
		{
			mid=(l+r)>>1;

			if(query(mid,y)>x)
				dan=mid,l=mid+1;
			else
				r=mid-1;
		}
		return dan;
	}
	else
	{
		dan=n-1;
		l=y,r=n-1;
		// if(query(y,r)<x)
		// 	printf("wa\n");
		if(query(y,r)<=x)
			return -1;
		while(l<=r)
		{
			mid=(l+r)>>1;
			if(query(y,mid)>x)
				dan=mid,r=mid-1;
			else
				l=mid+1;
		}
		return dan;
	}
	return -1;
}
std::vector<int> perm(int n)
{
	while(!q.empty())
		q.pop();
	int x,l,r,y,mid,last;
	std::vector<int> ans; 
	for(int i=0; i<n; i++)
		dan[i]=-1;
	l=0,r=n-1;
	// cout<<n<<endl;
	while(l<r)
	{
		mid=(l+r)>>1;
		// cout<<l<<' '<<mid<<' '<<n-1<<endl;
		if(query(l,mid)>0)
			r=mid;
		else
			l=mid+1;
	}
	x=l;
	last=dan[x]=0;
	minn=maxx=x;
	// cout<<x<<endl;
	for(int i=1; i<n; i++)
	{
		if(last>i)
			x=minn;
		else
			x=max(check(maxx,i,0,n),check(minn,i,1,n));
		if(x<minn)
		{
			last=query(x,maxx);
			dan[x]=i;
			for(int j=x+1; j<minn; j++)
				q.push(j);
		}
		else if(maxx<x)
		{
			last=query(minn,x);
			dan[x]=i;
			for(int j=maxx+1; j<x; j++)
				q.push(j);
		}
		else
			dan[q.top()]=i,q.pop();
		minn=min(minn,x),maxx=max(maxx,x);
		if(minn==0 && maxx==n-1)
		{
			x=i;
			for(int i=0; i<n; i++)
				if(dan[i]==-1)
					dan[i]=++x,ans.push_back(dan[i]);
				else
					ans.push_back(dan[i]);
			break;
		}
	}
	// cout<<"....\n";
	// for(int i=0; i<n; i++)
		// cout<<dan[i]<<' ';
	// cout<<endl;
	return ans;
}
void init(int c,int t)
{
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	// if(1<=c && c<=3)
	// 	n=10;
	// else if(4<=c && c<=8)
	// 	n=100;
	// else
	// 	n=30000;
	// while(t--)
	// 	cout<<"///\n",perm(n);
	return;
}
/*

--9:21

11:27----

11:30---?????????????

0 1
6
4 2 3 5 0 1

*/