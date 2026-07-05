#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=510;

int tid;
void init(int c, int t)
{
	tid=c;
	return;
}

void report(int c);

void invert(std::vector<int> s);

bool e[N][N];
int pos[N],lp;
bool vis[1000010];
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v)
{
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++)
		{
			e[i][j]=0;
		}
		e[i][i]=1;
	}
	for(int i=0;i<m;i++)
	{
		e[u[i]][v[i]]=1;
		e[v[i]][u[i]]=1;
	}
	if(k==3)
	{
		vector<vector<int>> op;
		for(int i=1;i<=n;i++)
		{
			int pr=0;
			for(int j=1;j<=n;j++)
			{
				if(!e[i][j])
				{
					if(pr)
					{
						e[i][pr]^=1,e[pr][i]^=1;
						e[i][j]^=1,e[j][i]^=1;
						e[pr][j]^=1,e[j][pr]^=1;
						vector<int> s={i,j,pr};
						op.push_back(s);
						pr=0;
					}
					else
					{
						pr=j;
					}
				}
			}
		}
		int res=0;
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				res+=e[i][j];
			}
		}
		report(res);
		for(vector<int> s:op)
		{
			invert(s);
		}
		return;
	}
	
	if(n<=8)
	{
		vector<int> S;
		for(int i=0;i<(1<<n);i++)
		{
			if(__builtin_popcount(i)==k) S.push_back(i);
		}
		mt19937 rnd(time(0));
		int ti=S.size()*n*3;
		ti=1e8/ti;
//		cerr<<" "<<S.size()<<" "<<ti<<"\n";
		int ans=0;
		vector<vector<int>> op;
		int val[110];
		while(ti--)
		{
			shuffle(S.begin(),S.end(),rnd);
			for(int i=1;i<=n;i++)
			{
				val[i]=0;
				for(int j=1;j<=n;j++)
				{
					if(j!=i && e[i][j]) val[i]|=(1<<j-1); 
				}
			}
			for(int i:S)
			{
				int sum=0;
				for(int j=1;j<=n;j++)
				{
					if(i&(1<<j-1))
					{
						sum+=__builtin_popcount(val[j]&i);
					}
				}
				if(sum*2<(k*(k-1)))
				{
					vis[i]=1;
					for(int j=1;j<=n;j++)
					{
						if(i&(1<<j-1))
						{
							val[j]^=i;
							val[j]^=(1<<j-1);
						}
					}
				}
				else
				{
					vis[i]=0;
				}
			}
			int sum=0;
			for(int i=1;i<=n;i++)
			{
				sum+=__builtin_popcount(val[i]);
			}
			sum/=2;
			if(sum>ans)
			{
				ans=sum;
				op.clear();
				for(int i:S)
				{
					if(vis[i])
					{
						vector<int> p;
						for(int j=1;j<=n;j++)
						{
							if(i&(1<<j-1))
							p.push_back(j);
						}
						op.push_back(p);
					}
				}
			}
		}
		report(ans);
		for(vector<int> p:op)
		{
			invert(p);
		}
		return;
	}
	//BF
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
.\starmap

*/
