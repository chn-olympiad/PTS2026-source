#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int tsk;
void init(int c,int t)
{
	tsk=c;
}
vector<int> perm(int n)
{
	vector<int> a;
	if(tsk==9||tsk==10)
	{
		a.resize(n+1);
		bool u[30005]={};
		for(int i=n-1,j=n;i>=0;--i)
		{
			int q=query(0,i);
			if(!u[q]) u[q]=1,a[i+1]=q;
			else u[j]=1,a[i+1]=j;
			while(u[j]) --j;
		}
		a.resize(n);
		return a;
	}
	if(tsk<=3)
	{
		int ret[10][10],z,o;
		for(int i=0;i<n;++i) a.push_back(i);
		for(int i=0;i<n;++i)
			for(int j=i;j<n;++j)
				ret[i][j]=query(i,j);
		for(int i=0;i<n;++i) if(ret[i][i]) z=i;
		for(int i=0;i<z;++i) if(ret[i][z]>1) o=i;
		for(int i=z+1;i<n;++i) if(ret[z][i]>1)
		{
			o=i;
			break;
		}
		while(1)
		{
			if(a[z]==0&&a[o]==1)
			{
				int mnl=n,mnr=n;
				bool ok=1;
				for(int i=0;ok&&i<n;++i)
				{
					mnr=n+1;
					for(int j=n-1;ok&&j>=i;--j)
					{
						if(ret[i][j]!=min(mnl,mnr)) ok=0;
						mnr=min(mnr,a[j]);
					}
					mnl=min(mnl,a[i]);
				}
				if(ok) return a;
			}
			next_permutation(a.begin(),a.end());
		}
	}
	else if(tsk==11||tsk==12)
	{
		a.resize(n);
		int l=0,r=n-1;
		while(l<r)
		{
			int mid=l+r>>1;
			if(query(l,mid)==0) l=mid+1;
			else r=mid;
		}
		int z=l,lstqry=1,curqry;
		bool exl=l;
		a[z]=0;
		if(exl) --l;
		else ++r;
		while(l>=0&&r<n)
		{
			curqry=query(l,r);
			if(curqry==lstqry)
			{
				exl^=1;
			}
			else if(curqry==lstqry+1)
			{
				if(exl) a[l]=lstqry;
				else a[r]=lstqry;
			}
			else if(curqry==lstqry+2)
			{
				if(exl) a[l]=lstqry,a[r]=lstqry+1;
				else a[r]=lstqry,a[l]=lstqry+1;
			}
			if(exl) --l;
			else ++r;
			lstqry=curqry;
		}
		--l,++r;
		while(l>=0) a[l]=n-l-1,--l;
		while(r<n) a[r]=r,++r;
		return a;
	}
	else return vector<int>{};
}
