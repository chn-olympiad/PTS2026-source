#include<iostream>
#include<algorithm>
#include"starmap.h"
using namespace std;
class edge
{
public:
	int u,v;
};
void init()
{
	return;
}
int f[506];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
	int cnt=0;
	for(int i=1;i<=n;i++)
	{
		f[i]=i;
	}
	int c=m;
	int add=0;
	int num=0;
	for(int i=1;i<=k-1;i++)
	{
		add+=i;
	}
	int max_n=0;
	for(int i=1;i<=n-1;i++)
	{
		max_n+=i;
	}
	for(int i=1;i<=p;i++)
	{
		c+=add;
		if(c>max_n)
		{
			int jkl=c-max_n;
			c=max_n-jkl;
		}
		num=max(num,c);
	}
	report(c);
	/*for(int i=0;i<u.size();i++)
	{
		e[i+1].u=u[i];
		e[i+1].v=v[i];
		f[u[i]]=f[v[i]];
	}
	vector<int> s;
	for(int i=1;i<=p;i++)
	{
		int vis[506];
		for(int i=1;i<=n;i++)
		{
			if(vis[f[i]]!=1)
			{
				cnt++;
				s[cnt]=i;
				vis[f[i]]=1;
			}
		}
		for(int i=0;i<s.size();i++)
		{
			for(int j=i+1;j<s.size();j++)
			{
				f[i]=f[j];
			}
		}
		if(cnt<k)
		{
			
		}
	}*/
}
