#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define pii pair<int,int>
#define a first
#define b second

void init(int c, int t) {
    return;
}
bool g[505][505];
int deg[505];
struct qii//quad
{
	int a,b,c,d;
};
vector<pii>P;
vector<qii>Q;
void og(int x,int y,int e=1)
{
	if(e)P.push_back({x,y});
	g[x][y]^=1,g[y][x]^=1;
}
void opg(int a,int b,int c,int d)
{
	Q.push_back({a,b,c,d});
	og(a,b,0),og(b,c,0),og(c,d,0),og(d,a,0);
}
int K,Pp;
vector<vector<int>>invs;
void inv(vector<int>v)
{
	// assert(v.size()==K);
	if(!Pp)return void();
	Pp--;invs.push_back(v);
}
void invr(vector<int>&v)
{
	if(!Pp)return void();
	Pp--;invs.push_back(v);
}
void quad(qii q)
{
	if(K==2)inv({q.a,q.b}),inv({q.b,q.c}),inv({q.c,q.d}),inv({q.d,q.a});
	else if(K==3)inv({q.a,q.b,q.c}),inv({q.c,q.d,q.a});
	else
	{
		vector<int>id;
		for(int i=1;1;i++)if(i!=q.a&&i!=q.b&&i!=q.c&&i!=q.d)
		{
			id.push_back(i);
			if(id.size()==K-2)break;
		}
		id.push_back(q.a);id.push_back(q.b);
		invr(id);
		id[K-2]=q.c;
		invr(id);
		id[K-1]=q.d;
		invr(id);
		id[K-2]=q.a;
		invr(id);
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	K=k;Pp=p;invs.clear();
	P.clear(),Q.clear();
    // report(6);
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)g[i][j]=i!=j;
    for(int i=1;i<=n;i++)deg[i]=n-1;
	for(int i=0;i<m;i++)g[u[i]][v[i]]=g[v[i]][u[i]]=0,deg[u[i]]--,deg[v[i]]--;
	int sum=0;
	for(int i=1;i<=n;i++)sum+=deg[i]&1;
		int las=0;
	int ss=0;
	for(int i=1;i<=n;i++)for(int j=1;j<i;j++)ss+=g[i][j];
	if(k%4==2&&ss%2==1)
		{
			vector<int>id;for(int i=1;i<=k;i++)id.push_back(i);
			inv(id);
			for(int i=1;i<=k;i++)for(int j=1;j<i;j++)og(i,j,0);
				for(int i=1;i<=k;i++)deg[i]++;
		}
	for(int i=1;i<=n;i++)if(deg[i]&1)
	{
		if(las==0)las=i;
		else
		{
			og(las,i);
			if(k%2==0)
			{
				og(las,i,0);
				vector<int>id;int ii=i;
				for(int i=1;1;i++)if(i!=ii&&i!=las)
				{
					id.push_back(i);
					og(i,ii,0),og(i,las,0);
					if(id.size()==K-1)break;
				}
				id.push_back(i);
				invr(id);
				id[K-1]=las;
				invr(id);
			}
			las=0;
		}
	}
	ss=0;
	for(int i=1;i<=n;i++)for(int j=1;j<i;j++)ss+=g[i][j];
bool flag=0;
		if(k%4==3&&ss%2==1)
		{
			vector<int>id;for(int i=1;i<=k;i++)id.push_back(i);
			inv(id);
			for(int i=1;i<=k;i++)for(int j=1;j<i;j++)og(i,j,0);
		}
	if(k%4==0&&ss%2==1)
	{
		int ii=n-1,las=n-2;
				og(las,ii);
				vector<int>id;
				for(int i=1;1;i++)if(i!=ii&&i!=las)
				{
					id.push_back(i);
					og(i,ii,0),og(i,las,0);
					if(id.size()==K-1)break;
				}
				id.push_back(ii);
				invr(id);
				id[K-1]=las;
				invr(id);
				flag=1;
	}
	//after ogs
	for(int i=1;i<=n-3;i++)
	{
		int las=0;
		for(int j=i+1;j<=n;j++)if(g[i][j])
		{
			if(las==0)las=j;
			else
			{
				int p=i+1;
				while(p==j||p==las)p++;
				opg(j,i,las,p);
				las=0;
			}
		}
	}
	int f=g[n-1][n-2];//triangle?
	if(flag)f=1;
	if(k%4==3)
	{
		report(n*(n-1)/2-sum/2);
		for(auto q:Q)quad(q);
		// if(f)inv({n-2,n-1,n});
	}
	if(k%4==0)
	{
		report(n*(n-1)/2-f);
		for(auto q:Q)quad(q);
	}
	if(k%4==1)
	{
		if(f==1)
		{
			if(sum==0)report(n*(n-1)/2-3);
			else report(n*(n-1)/2-sum/2-1);
		}
		else report(n*(n-1)/2-sum/2);
		for(auto q:Q)quad(q);
		if(f&&sum)
		{
			auto p=P[0];
			int id1=0,id2=0,id3=0;
			for(int i=1;i<=n;i++)if(i!=p.a&&i!=p.b){id1=i;break;}
			for(int i=1;i<=n;i++)if(i!=p.a&&i!=p.b&&i!=id1){id2=i;break;}
			if(p.a>=n-2&&p.b>=n-2);
			else if(p.b>=n-2)
			{
				if(p.b==n-2)quad({p.a,n-2,n-1,n});
				if(p.b==n-1)quad({p.a,n-1,n-2,n});
				if(p.b==n-0)quad({p.a,n,n-1,n-2});
			}
			else
			{
				quad({p.a,n,n-1,p.b});
				quad({n-2,id1,p.b,n-1});
				quad({n-2,id1,p.a,n});
				// quad({14,16,18,20});
			}
		}
	}
	if(k%4==2)
	{
		report(n*(n-1)/2);
		for(auto q:Q)quad(q);
	}
for(auto v:invs)invert(v);
}