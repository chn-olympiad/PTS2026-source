#include"starmap.h"
#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
const int N=1e6+10,mod=1e9+7;
int c;
void init(int c,int t){::c=c;}
int deg[510],mat[510][510];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
	if(c>=5&&c<=7)
	{
		memset(deg,0,sizeof(deg));
		memset(mat,0,sizeof(mat));
		priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
		for(int i=0;i<m;i++)
		{
			if(u[i]>v[i]) swap(u[i],v[i]);
			mat[u[i]][v[i]]=1;
			deg[u[i]]++,deg[v[i]]++;
		}
		int s=0;
		vector<int>vec;
		for(int i=1;i<=n;i++)
		{
			if(deg[i]%2==(n-1)%2) s+=n-1;
			else s+=n-2,vec.push_back(i);
		}
		report(s/2);
		for(int i=0;i<vec.size();i+=2) mat[vec[i]][vec[i+1]]^=1;
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(!mat[i][j]) pq.push({i,j});
		while(pq.size())
		{
			auto p=pq.top();pq.pop();
			auto q=pq.top();pq.pop();
			if(p==q) continue;
			invert({p.fi,p.se,q.se});
			pq.push({p.se,q.se});
		}
		return;
	}
	if(k%2!=0)
	{
		for(int i=1;i<=n;i++)
		{
			if(deg[i]%2==(n-1)%2) s+=n-1;
			else s+=n-2;
		}
		int e=s/2;
		if(e%2!=m%2&&k%4==1) e-=3;
		report(e);
		return;
	}
	int e=n*(n-1)/2;
	if(e%2!=m%2&&k%4==0) e--;
	report(e);
}
/*
by Shellchen.
这题似乎是朝花的加强版，但是我不会。
预期得分：<=34，极有可能会挂。 
*/
