#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
int tid;
void init(int _tid,int t)
{
	tid=_tid;
}
int n,m,k,p;
int a[505][505];
namespace Sub1
{
	bitset<268435456> vis;
	int id[15][15],itot;
	int X[105],Y[105];
	int op[105],otot;
	int stk[100020];
	int ans[100020],atot,mx;
	bool dfs1(int msk,int d)
	{
		if(__builtin_popcount(msk)>mx)
		{
			mx=__builtin_popcount(msk);
			for(int i=1;i<=d;i++) ans[i]=stk[i];
			atot=d;
			return mx==n*(n-1)/2;
		}
		if(d==p) return false;
		for(int i=1;i<=otot;i++)
		{
			if(__builtin_popcount(msk&op[i])>k*(k-1)/4) continue;
			if(vis[msk^op[i]]) continue;
			vis[msk^op[i]]=true;
			stk[d+1]=op[i];
			if(dfs1(msk^op[i],d+1)) return true;
		}
		for(int i=1;i<=otot;i++)
		{
			if(__builtin_popcount(msk&op[i])<=k*(k-1)/4) continue;
			if(vis[msk^op[i]]) continue;
			vis[msk^op[i]]=true;
			stk[d+1]=op[i];
			if(dfs1(msk^op[i],d+1)) return true;
		}
		return false;
	}
	void solve()
	{
		itot=otot=atot=0;
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) id[i][j]=itot,X[itot]=i,Y[itot]=j,itot++;
		for(int s=0;s<(1<<n);s++)
		{
			if(__builtin_popcount(s)!=k) continue;
			op[++otot]=0;
			for(int i=0;i<n;i++) if(s>>i&1) for(int j=i+1;j<n;j++) if(s>>j&1) op[otot]|=1<<id[i+1][j+1];
		}
		//~ shuffle(op+1,op+otot+1,rnd);
		int cur=0;
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(a[i][j]) cur|=1<<id[i][j];
		mx=__builtin_popcount(cur);
		vis.reset();
		vis[cur]=1;dfs1(cur,0);
		report(mx);
		for(int i=1;i<=atot;i++)
		{
			static set<int> st;st.clear();
			static vector<int> vec;vec.clear();
			for(int j=0;j<itot;j++) if(ans[i]>>j&1) st.insert(X[j]),st.insert(Y[j]);
			for(int x:st) vec.push_back(x);
			//~ for(int x:vec) printf("%d ",x);printf("\n");
			invert(vec);
		}
	}
}
namespace Sub3
{
	int deg[505];
	set<int> st[505];
	set<int> ok;
	void addedge(int x,int y)
	{
		a[x][y]=a[y][x]=1;
		st[x].erase(y);st[y].erase(x);
		deg[x]--;deg[y]--;
		if(deg[x]==1) ok.erase(x);
		if(deg[y]==1) ok.erase(y);
	}
	void deledge(int x,int y)
	{
		a[x][y]=a[y][x]=0;
		st[x].insert(y);st[y].insert(x);
		deg[x]++;deg[y]++;
		if(deg[x]==2) ok.insert(x);
		if(deg[y]==2) ok.insert(y);
	}
	void flip(int x,int y)
	{
		if(a[x][y]) deledge(x,y);
		else addedge(x,y);
	}
	void solve()
	{
		ok.clear();
		for(int i=1;i<=n;i++) st[i].clear();
		memset(deg,0,sizeof(deg));
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(!a[i][j]) deg[i]++,deg[j]++,st[i].insert(j),st[j].insert(i);
		int ans=0;
		for(int i=1;i<=n;i++) ans+=deg[i]&1;
		for(int i=1;i<=n;i++) if(deg[i]>=2) ok.insert(i);
		report(n*(n-1)/2-ans/2);
		while(ok.size())
		{
			int x=*ok.begin();
			int y=*st[x].begin(),z=*st[x].rbegin();
			flip(x,y);flip(x,z);flip(y,z);
			invert({x,y,z});
		}
	}
}
void starmap(int N,int M,int K,int P,vector<int> X,vector<int> Y)
{
	n=N;m=M;k=K;p=P;
	memset(a,0,sizeof(a));
	for(int i=0;i<m;i++) a[X[i]][Y[i]]=a[Y[i]][X[i]]=1;
	if(1<=tid && tid<=2)
	{
		Sub1::solve();
		return;
	}
	if(5<=tid && tid<=7)
	{
		Sub3::solve();
		return;
	}
}
