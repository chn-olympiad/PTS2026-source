#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<vector>
#include<deque>
#define int long long
#define mod 998244353
using namespace std;
int T,cid,n,m,a[1001],b[1001];
namespace BAOLI1
{
	deque <int> A;
	vector <int> now;
	bool ans;
	void dfs(int w)
	{
		if(w==n-m+1)
		{
			while(!A.empty()) A.pop_back();
			for(int i=1;i<=n;i++)
			{
				A.push_back(a[i]);
			}
			for(int w:now)
			{
				if(w==0)
				{
					int w=A.front();
					A.pop_front();
					w^=A.front();
					A.pop_front();
					A.push_back(w);
				}
				else
				{
					int w=A.back();
					A.pop_back();
					w^=A.back();
					A.pop_back();
					A.push_front(w);
				}
			}
//			cerr<<"::";
//			for(int w:now) cerr<<w+1<<" ";
//			cerr<<"\n";
			for(int i=0;i<m;i++)
			{
				if(A[i]!=b[i+1]) return;
			}
			ans=1;
			cout<<"Yes\n";
			for(int w:now) cout<<w+1<<" ";
			cout<<"\n";
			return;
		}
		now.push_back(0);
		dfs(w+1);
		if(ans) return;
		now.back()=1;
		dfs(w+1);
		now.pop_back();
	}
	void work()
	{
		ans=0;
		now.clear();
		dfs(1);
		if(!ans)
		{
			cout<<"No\n";
		}
	}
}
int xo[1001],f[301][301],to[301][301];
int get(int l,int r)
{
	return xo[r]^xo[l-1];
}
signed main()
{
//	freopen("night4.in","r",stdin);
//	freopen("night4.out","w",stdout);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>cid>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
		}
		if(cid<=2)
		{
			BAOLI1::work();
			continue;
		}
		else
		{
			for(int i=1;i<=n;i++)
			{
				xo[i]=xo[i-1]^a[i];
			}
			if(xo[n]==b[1])
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
				{
					cout<<"1 ";
				}
				cout<<"\n";
			}
			else
			{
				cout<<"No\n";
			}
		}
	}
}
/*
考虑每条边被经过的概率
算出这条边是轻边的概率后，对期望的贡献就是子树大小
考虑算是重边的概率
f_{i,j} 表示 i 重链长 j 的概率
转移枚举前后缀，背包卷起来
不是，直接退背包即可，得到其他子树的和的概率，再枚举自己的长度，这样复杂度是啥？
相当于选我一个儿子，选其他人一个儿子，一对点有 2 的贡献，那是 n^2 
关键：不能有来自同一子树的贡献 
*/ 
