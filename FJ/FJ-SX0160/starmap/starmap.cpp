#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t)
{
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
	return;
}
bool ji=false;
bool b[510][510],a[510];
	vector<int >e[250010];
int tt=0,pp,ans,nn,kk;
bool shen(int x,vector<int> h)
{
	int v=1;
	for(int i=1;i<=nn;i++)a[i]=false;
	h.push_back(x);
	a[x]=true;
	for(int i=2;i<=kk;i++)
	{
		int x=1000000,y=0;
		for(int j=1;j<=nn;j++)
			if(!a[j])
			{
				int s=0;
				for(int k=1;k<=nn;k++)
					if(a[k])
						s+=b[j][k];
				if(s<x)
					x=s,y=j;
			}
		h.push_back(y);
		a[y]=true;
	}
	if(h.size()!=kk)return false;
	int s=0;
	for(int i=0;i<kk;i++)
		for(int j=i+1;j<kk;j++)
			s+=b[h[i]][h[j]];
	int zong=(kk)*(kk-1)/2;
	if(zong-s>s)
	{
		if(tt==pp)
		{
			int sss=ans+(zong-s)-s;
			for(int i=0;i<kk;i++)
			for(int j=0;j<kk;j++)
			b[h[i]][h[j]]=!b[h[i]][h[j]];
			
			int ss=0;
			for(int k=1;k<=tt;k++)
			{
				ss=0;
				for(int i=0;i<kk;i++)
				for(int j=i+1;j<kk;j++)
				ss+=b[e[k][i]][e[k][j]];
				ss=(zong-ss)-ss;
				if(sss+ss>ans)
				{
					for(int i=0;i<kk;i++)
					for(int j=0;j<kk;j++)
					b[e[k][i]][e[k][j]]=!b[e[k][i]][e[k][j]];
					e[k]=h;
					ans=sss+ss;
					return true;
				}
			}
			for(int i=0;i<kk;i++)
			for(int j=0;j<kk;j++)
			b[h[i]][h[j]]=!b[h[i]][h[j]];
			return false;
		}
		e[++tt]=h;
		for(int i=0;i<kk;i++)
		for(int j=0;j<kk;j++)
			b[h[i]][h[j]]=!b[h[i]][h[j]];
		ans=ans+(zong-s)-s;
		return true;
	}
	return false;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	kk=k;
	ans=m;
	nn=n;
	pp=p;
	tt=0;
	memset(b,0,sizeof(b));
	for(int i=0;i<m;i++)
		b[u[i]][v[i]]=b[v[i]][u[i]]=true;
	for(int kk=1;kk<=n;kk++)
	for(int i=1;i<=n;i++)
	{
		ji=false;
		vector<int >d;
		while(shen(i,d))ji=false;
	}
	memset(b,0,sizeof(b));
	ans=0;
	for(int i=0;i<m;i++)
		b[u[i]][v[i]]=b[v[i]][u[i]]=true;
	for(int kk=1;kk<=tt;kk++)
	{
		for(int i=0;i<k;i++)
			for(int j=0;j<k;j++)
			{
				b[e[kk][i]][e[kk][j]]=!b[e[kk][i]][e[kk][j]];
			}
	}
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			ans+=b[i][j];
	report(ans);
	for(int i=1;i<=tt;i++)
	{
	//	for(int j=0;j<k;j++)
	//		cout<<e[i][j]<<" ";
	//	cout<<endl;
		invert(e[i]);
	}
}
