#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

static int C;

void init(int c, int t) {
	C=c;
	return;
}

namespace guessans
{
	int solve(int n,int m,int k,int p,vector<vector<bool>>mp,vector<vector<int>>&opt)
	{
		// 只三元环还是肤浅了。手玩一下发现 k=3 可以组成任意长度的环。
		// 已经到达上界的充要条件是，将无边视作 -1，有边视作 1，不存在负环。
		// 感觉这个是非常对的结论。
		// 引理：必定不存在相邻的两条 empty 的边
		
		// 所有 2f 结构都可以形成 4 元环。+1f 会困难许多，但是操作有自反性，所以可以随意 1f 操作一次后当作 仅有 2f 操作来做。
		// 4 元环，若存在两个相邻的没有边，则可以将这两条边转移到任意位置（2f）。所以还是寻找相邻的边。
		// 先枚举两点，做整体 2f 操作，为后面剪枝。
		
		// 希望多冲一点。
		
		auto opt2kf=[&](int x,int y,vector<int>vec)
		{
			int divoth=vec.size()%(k-1);
			if((vec.size()-divoth*(k-1))&1)vec.pop_back();
			unordered_set<int>used;
			for(auto x:vec)used.insert(x);
			for(auto tmp:vec)
			{
				mp[x][tmp]=!mp[x][tmp];
				mp[tmp][x]=!mp[tmp][x];
				mp[y][tmp]=!mp[y][tmp];
				mp[tmp][y]=!mp[tmp][y];
			}
			while(vec.size()>=k-1)
			{
				vector<int>res;
				while(res.size()<k-1)
				{
					res.push_back(vec.back());
					vec.pop_back();
				}
				res.push_back(x);
				opt.push_back(res);
				res.pop_back();
				res.push_back(y);
				opt.push_back(res);
			}
			if(vec.empty())return ;
			for(auto x:vec)used.insert(x);
			used.insert(x);
			used.insert(y);
			vector<int>free;
			for(int i=1;i<=n;i++)
			{
				if(!used.count(i))free.push_back(i);
				if(free.size()==k-1-vec.size()/2)break;
			}
			vector<int>vecl,vecr;
			for(int i=0;i<vec.size()/2;i++)vecl.push_back(vec[i]);
			for(int i=vec.size()/2;i<vec.size();i++)vecr.push_back(vec[i]);
			vector<int>tmp=free;
			tmp.push_back(x);
			for(auto x:vecl)tmp.push_back(x);
			opt.push_back(tmp);
			tmp=free;
			tmp.push_back(x);
			for(auto x:vecr)tmp.push_back(x);
			opt.push_back(tmp);
			tmp=free;
			tmp.push_back(y);
			for(auto x:vecl)tmp.push_back(x);
			opt.push_back(tmp);
			tmp=free;
			tmp.push_back(y);
			for(auto x:vecr)tmp.push_back(x);
			opt.push_back(tmp);
		};
		
		auto opt4f=[&](int x,int y,int a,int b)
		{
			vector<int>free;
			int cnt=0;
			for(int i=1;i<=n;i++)
			{
				if(i!=x&&i!=y&&i!=a&&i!=b)free.push_back(i),cnt++;
				if(free.size()==k-2)break;
			}
			free.push_back(x);
			free.push_back(a);
			opt.push_back(free);
			free.pop_back();
			free.push_back(b);
			opt.push_back(free);
			free.pop_back();
			free.pop_back();
			free.push_back(y);
			free.push_back(a);
			opt.push_back(free);
			free.pop_back();
			free.push_back(b);
			opt.push_back(free);
			mp[x][a]=!mp[x][a];
			mp[a][x]=!mp[a][x];
			mp[x][b]=!mp[x][b];
			mp[b][x]=!mp[b][x];
			mp[y][a]=!mp[y][a];
			mp[a][y]=!mp[a][y];
			mp[y][b]=!mp[y][b];
			mp[b][y]=!mp[b][y];
		};
		
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				vector<int>pool;
				for(int k=1;k<=n;k++)if(k!=i&&k!=j&&mp[i][k]==0&&mp[j][k]==0)
				{
					pool.push_back(k);
				}
				opt2kf(i,j,pool);
			}
		}
		
		while(1)
		{
			vector<vector<int>>cntp(n+1);
			for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(!mp[i][j])cntp[i].push_back(j),cntp[j].push_back(i);
			vector<int>pool;
			for(int i=1;i<=n;i++)if(cntp[i].size()>=2)pool.push_back(i);
			if(pool.empty())break;
			pair<int,int>lste;
			for(auto x:pool)
			{
				for(auto i:cntp[x])
				{
					for(auto j:cntp[x])
					{
						if(i==j)break;
						if(mp[x][i]||mp[x][j])continue;
						for(int k=1;k<=n;k++)
						{
							if(mp[k][i]+mp[k][j]<2)
							{
								opt4f(x,k,i,j);
							}
						}
					}
				}
			}
		}
		int cnt=0;
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)cnt+=mp[i][j];
		}
		return cnt;
	}
	int solve1f(int n,int m,int k,int p,vector<vector<bool>>mp,vector<vector<int>>&opt)
	{
		vector<int>_tmp;
		for(int i=1;i<=k;i++)
		{
			_tmp.push_back(i);
		}
		opt.push_back(_tmp);
		
		for(int i=1;i<=k;i++)for(int j=1;j<=k;j++)if(i^j)mp[i][j]=!mp[i][j];
		
		auto opt2kf=[&](int x,int y,vector<int>vec)
		{
			int divoth=vec.size()%(k-1);
			if((vec.size()-divoth*(k-1))&1)vec.pop_back();
			unordered_set<int>used;
			for(auto x:vec)used.insert(x);
			for(auto tmp:vec)
			{
				mp[x][tmp]=!mp[x][tmp];
				mp[tmp][x]=!mp[tmp][x];
				mp[y][tmp]=!mp[y][tmp];
				mp[tmp][y]=!mp[tmp][y];
			}
			while(vec.size()>=k-1)
			{
				vector<int>res;
				while(res.size()<k-1)
				{
					res.push_back(vec.back());
					vec.pop_back();
				}
				res.push_back(x);
				opt.push_back(res);
				res.pop_back();
				res.push_back(y);
				opt.push_back(res);
			}
			if(vec.empty())return ;
			for(auto x:vec)used.insert(x);
			used.insert(x);
			used.insert(y);
			vector<int>free;
			for(int i=1;i<=n;i++)
			{
				if(!used.count(i))free.push_back(i);
				if(free.size()==k-1-vec.size()/2)break;
			}
			vector<int>vecl,vecr;
			for(int i=0;i<vec.size()/2;i++)vecl.push_back(vec[i]);
			for(int i=vec.size()/2;i<vec.size();i++)vecr.push_back(vec[i]);
			vector<int>tmp=free;
			tmp.push_back(x);
			for(auto x:vecl)tmp.push_back(x);
			opt.push_back(tmp);
			tmp=free;
			tmp.push_back(x);
			for(auto x:vecr)tmp.push_back(x);
			opt.push_back(tmp);
			tmp=free;
			tmp.push_back(y);
			for(auto x:vecl)tmp.push_back(x);
			opt.push_back(tmp);
			tmp=free;
			tmp.push_back(y);
			for(auto x:vecr)tmp.push_back(x);
			opt.push_back(tmp);
		};
		
		auto opt4f=[&](int x,int y,int a,int b)
		{
			vector<int>free;
			int cnt=0;
			for(int i=1;i<=n;i++)
			{
				if(i!=x&&i!=y&&i!=a&&i!=b)free.push_back(i),cnt++;
				if(free.size()==k-2)break;
			}
			free.push_back(x);
			free.push_back(a);
			opt.push_back(free);
			free.pop_back();
			free.push_back(b);
			opt.push_back(free);
			free.pop_back();
			free.pop_back();
			free.push_back(y);
			free.push_back(a);
			opt.push_back(free);
			free.pop_back();
			free.push_back(b);
			opt.push_back(free);
			mp[x][a]=!mp[x][a];
			mp[a][x]=!mp[a][x];
			mp[x][b]=!mp[x][b];
			mp[b][x]=!mp[b][x];
			mp[y][a]=!mp[y][a];
			mp[a][y]=!mp[a][y];
			mp[y][b]=!mp[y][b];
			mp[b][y]=!mp[b][y];
		};
		
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				vector<int>pool;
				for(int k=1;k<=n;k++)if(k!=i&&k!=j&&mp[i][k]==0&&mp[j][k]==0)
				{
					pool.push_back(k);
				}
				opt2kf(i,j,pool);
			}
		}
		
		while(1)
		{
			vector<vector<int>>cntp(n+1);
			for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(!mp[i][j])cntp[i].push_back(j),cntp[j].push_back(i);
			vector<int>pool;
			for(int i=1;i<=n;i++)if(cntp[i].size()>=2)pool.push_back(i);
			if(pool.empty())break;
			pair<int,int>lste;
			for(auto x:pool)
			{
				for(auto i:cntp[x])
				{
					for(auto j:cntp[x])
					{
						if(i==j)break;
						if(mp[x][i]||mp[x][j])continue;
						for(int k=1;k<=n;k++)
						{
							if(mp[k][i]+mp[k][j]<2)
							{
								opt4f(x,k,i,j);
							}
						}
					}
				}
			}
		}
		int cnt=0;
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)cnt+=mp[i][j];
		}
		return cnt;
	}
}

namespace forcek3
{
	void solve(int n,int m,int k,int p,vector<vector<bool>>&mp)
	{
		vector<vector<int>>opt;
		for(int i=1;i<=n;i++)
			for(int j=1;j<i;j++)
				for(int k=1;k<j;k++)
				{
					if(mp[i][j]+mp[j][k]+mp[i][k]<=1)
					{
						opt.push_back(vector<int>{i,j,k});
						mp[i][j]=!mp[i][j];
						mp[j][i]=!mp[j][i];
						mp[i][k]=!mp[i][k];
						mp[k][i]=!mp[k][i];
						mp[j][k]=!mp[j][k];
						mp[k][j]=!mp[k][j];
					}
				}
		while(1)
		{
			vector<vector<int>>cntp(n+1);
			for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(!mp[i][j])cntp[i].push_back(j),cntp[j].push_back(i);
			vector<int>pool;
			for(int i=1;i<=n;i++)if(cntp[i].size()>=2)pool.push_back(i);
			if(pool.empty())break;
			for(auto i:pool)
			{
				for(auto j:cntp[i])
				{
					for(auto k:cntp[i])
					{
						if(k==j)break;
						if(mp[i][j]+mp[i][k]+mp[j][k]<=1)
						{
							opt.push_back(vector<int>{i,j,k});
							mp[i][j]=!mp[i][j];
							mp[j][i]=!mp[j][i];
							mp[i][k]=!mp[i][k];
							mp[k][i]=!mp[k][i];
							mp[j][k]=!mp[j][k];
							mp[k][j]=!mp[k][j];
						}
					}
				}
			}
		}
		int tot=0;
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(mp[i][j])tot++;//else cerr<<i<<' '<<j<<endl;
		report(tot);
		for(auto x:opt)invert(x);
	}
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	vector<vector<bool>>mp(n+1,vector<bool>(n+1));
	for(int i=0;i<m;i++)
	{
		mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
	}
	if(k==1)
	{
		report(m);
		return;
	}
	if(k==2)
	{
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
			{
				if(!mp[i][j])
					invert(vector<int>{i,j});
			}
		return ;
	}
	if(k==3)
	{
		forcek3::solve(n,m,k,p,mp);
		return ;
	}
	else
	{
		vector<vector<int>>opt1,opt2;
		int ans1,ans2;
		ans1=guessans::solve(n,m,k,p,mp,opt1);
		ans2=guessans::solve1f(n,m,k,p,mp,opt2);
		if(ans1>ans2)
		{
			report(ans1);
			if(opt1.size()<=p)for(auto x:opt1)invert(x);
		}
		else
		{
			report(ans2);
			if(opt2.size()<=p)for(auto x:opt2)invert(x);
		}
	}
}