#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
int C,T;
int d1[N],pd[N];
int a[11][11];
vector<int> ans;
void init(int c, int t) {
	C=c; T=t;
    return;
}

bool check(int x,int u)
{
	d1[x]=u;
	bool f[11];
	memset(f,0,sizeof(f));
	int minl=0;
	for(int i=x;i>=0;i--)
	{
		f[d1[i]]=true;
		while(f[minl]) minl++;
		if(minl!=a[i][x]) return false;
	}
	return true;	
}

bool dfs(int dep,int n)
{
	if(dep>=n) return true;
	for(int i=0;i<n;i++)
		if(!pd[i] and check(dep,i)) {
			pd[i]=true;
			d1[dep] = i;
			if(dfs(dep+1,n)) return true;
			pd[i]=false;
		}
	return false;
}

int half(int l,int r)
{
	int mid;
	while(l<=r)
	{
		mid=(l+r)/2;
		if(!query(l,mid)) l=mid+1;//(l,mid)no
		else r=mid-1;
	}
	return l;
}

int lhalf(int l,int r,int k,int dl)
{
	int mid;
	while(l<=r)
	{
		mid=(l+r)/2;
		if(query(dl,mid)==k) l=mid+1;//(l,mid)no
		else r=mid-1;
	}
	return l;
}

int rhalf(int l,int r,int k,int dr)
{
	int mid;
	while(l<=r)
	{
		mid=(l+r)/2;
		if(query(mid,dr)==k) r=mid-1;//(l,mid)no
		else l=mid+1;
	}
	return r;
}

vector<int> perm(int n) {
	ans.clear();
	if(C<=3)
	{
		memset(pd,0,sizeof(pd));
		for(int i=0;i<n;i++)
			for(int j=i;j<n;j++)
				a[i][j]=a[j][i]=query(i,j);
		dfs(0,n);
		for(int i=0;i<n;i++)
			ans.push_back(d1[i]);
		return ans;
	}
	if(C>=9 and C<=10)
	{
		memset(d1,0,sizeof(d1));
		d1[0]=0;
		int minl=1;
		int to=1;
		for(int i=1;i<n;i++)
		{
			int x=query(0,i);
			if(x==minl) continue;
			d1[i]=minl++;
			while(minl<x)
			{
				while(d1[to]) to++;
				d1[to] = minl++;
			}
		}
		for(int i=0;i<n;i++)
			ans.push_back(d1[i]);
		return ans;
	}
	if(C>=11 and C<=12)
	{
		memset(pd,0,sizeof(pd));
		for(int i=0;i<n-1;i++)
		{
			int x=query(i+1,n-1);
			pd[x] = true;
			ans.push_back(x);
			if(!x) break;
		}
		for(int i=0;i<n;i++)
		{
			if(pd[i]) continue;
			ans.push_back(i);
		}
		return ans;
	}
	memset(d1,0,sizeof(d1));
	memset(pd,0,sizeof(pd));
	int lf=query(1,n-1),rf=query(0,n-2);
	d1[0] = lf,d1[n-1] = rf;
	pd[lf] =pd[rf] = true;
	int k=half(0,n-1);
	int kk=k;
	int minl=1,cnt=1;
	int to=k+1;
	d1[k]=0;
	pd[0] = true;
	int dl=k,dr=k;
	while(minl<=n-1)
	{
		if(pd[lf] and pd[rf]) break;
		if(pd[lf] or pd[rf])
		{
			if(pd[lf]) k=lhalf(dr+1,n-1,minl,dl),dr=k;
			else k=rhalf(0,dl-1,minl,dr),dl=k;
		}
		else if(query(dl,n-1)<=minl) k=rhalf(0,dl-1,minl,dr),dl=k;
		else k=lhalf(dr+1,n-1,minl,dl),dr=k;
		d1[k] = minl; pd[minl]=true;
		minl = query(dl,dr);
		int to=dl+1;
		while(cnt<minl)
		{
			while(pd[cnt]) cnt++;
			if(cnt>=minl) break;
			while(d1[to] or to==kk) to++;
			d1[to]=cnt++;
		}
	}
	for(int i=0;i<n;i++)
	{
		if(d1[i] or i==kk) ans.push_back(d1[i]);
		else
		{
			while(pd[cnt]) cnt++;
			ans.push_back(cnt++);
		}
	}
	return ans;
}
