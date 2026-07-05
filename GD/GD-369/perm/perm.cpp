#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int n,m,o,f[30100];
struct jg 
{
	long long x,y;	
}a[30100];
bool cp(jg a,jg b)
{
	return a.x>b.x;
}
std::vector<int> perm(int n)
{
	vector<int> d;
	o=0;
	for(int i=0;i<n;i++)
	{
		d.push_back(0);
	}
	int y=n,z=0;
	for(int i=n-1;i>0;i--)
	{
		int x=query(0,i-1);
		//cout<<0<<' '<<i-1<<' '<<x<<"\n";
		if(x<y)
		{
			d[i]=x;
			f[x]=1;
			y=x;
		}
		else
		{
			a[++o]={x,i};
		}
		if(x==0)
		{
			z=i;
			break;
		}
	}
	d[z]=0;
	f[0]=1;
	y=n;
	for(int i=0;i<z;i++)
	{
		int x=query(i+1,n-1);
		if(x<y)
		{
			d[i]=x;
			f[x]=1;
			y=x;
		}
		else
		{
			a[++o]={x,i};
		}
	}
	sort(a+1,a+o+1,cp);
	y=n-1; 
	for(int i=1;i<=o;i++)
	{
		for(;y>=0&&f[y];y--){}
		d[a[i].y]=y;
		f[y]=1;
	}
	for(int i=0;i<=n;i++)
	{
	//	cout<<d[i]<<' ';
		f[i]=0;
	}
	return d;
}
void init(int c, int t)
{
	o=0;
	//freopen("perm1.in","r",stdin); 
	return ;
}

