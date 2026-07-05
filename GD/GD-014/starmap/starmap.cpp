#include "starmap.h"
#include<vector>
#include<iostream>
#include<bitset>
#include<random>
#include<algorithm>
using namespace std;
int n,m,k,p;
mt19937 rnd(123);
void init(int c, int t) {
    return;
}
vector <vector <int> > tuan;
bitset<502> edg[502],Te;
vector <int> now;
int SZ=0;
void dfs(int w,int cnt)
{
	if(w==n+1)
	{
		if(cnt!=k) return;
		tuan.push_back(now);
		return;
	}
	dfs(w+1,cnt);
	if(cnt!=k)
	{
		now.push_back(w);
		dfs(w+1,cnt+1);
		now.pop_back();
	}
}
vector <vector <int> > op;
void starmap(int N, int M, int K, int P, std::vector<int> u,std::vector<int> v) {
    n=N;m=M,k=K,p=P;
    op.clear();
    tuan.clear();
	if(k!=3)
	{
    	dfs(1,0);
	}
	for(int i=1;i<=n;i++)
	{
		for(int z=1;z<=n;z++)
		{
			if(i!=z)
			edg[i][z]=1;
			else
			{
				edg[i][z]=0;
			}
		}
	}
	for(int i=0;i<m;i++)
	{
		edg[u[i]][v[i]]=edg[v[i]][u[i]]=0;
	}
	int ans=m;
    while(1)
    {
    	vector <int> ma;
    	int maval=0;
//    	cerr<<ans<<"\n";
		if(k==3)
		{
			for(int i=1;i<=n;i++)
			{
				int u1=edg[i]._Find_first();
				if(u1>n) continue;
				int u2=edg[i]._Find_next(u1);
				if(u2>n) continue;
				maval=2+edg[u1][u2];
				ma.push_back(i);
				ma.push_back(u1);
				ma.push_back(u2);
				break;
			}
		}
		else
		{
			if(rnd()%1000==0) shuffle(tuan.begin(),tuan.end(),rnd);
			for(auto w:tuan)
			{
				int cnt=0;
				for(int i=0;i<w.size();i++)
				{
					for(int z=i+1;z<w.size();z++)
					{
						cnt+=edg[w[i]][w[z]];
					}
				}
				if(cnt>maval)
				{
					maval=cnt;
					ma=w;
				}
			}
		}
		if(maval-(k*(k-1)/2-maval)>0)
		{
			ans+=maval-(k*(k-1)/2-maval);
			for(int i=0;i<ma.size();i++)
			{
				for(int z=i+1;z<ma.size();z++)
				{
					edg[ma[i]][ma[z]]=edg[ma[z]][ma[i]]=(edg[ma[i]][ma[z]]^1);
				}
			}
			op.push_back(ma);
		}
		else
		{
			break;
		}
	}
	report(ans);
	for(auto w:op)
	{
		invert(w);
	}
}
/*
一眼流
即对于一个 01 序列 a，他的贡献是考虑每条边 m，(a_u^a_v^init_i) 
m 很大没啥性质
一个序列 a 可以被生成？
哦读错提了
暴力剑流可以 16 分。。。
k=3?依旧暴力建流。。。
获得28分。。。
刻画流的过程，即每次选一个大 k 的团满足其中边最少
流
建立最小割
ab 不同边会有
不好建

*/
