#include "starmap.h"
#include<ctime>
#include<random>
#include<algorithm>
constexpr int N=500;
std::mt19937 rnd(time(0));
void init(int c,int t)
{
    return;
}
int mtx[N+5][N+5],a[N+5];
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v)
{
	std::vector<std::vector<int> >re,now;
	for(int i=1;i<=n;i++)
	{
		a[i]=i;
		for(int j=1;j<=n;j++)
			mtx[i][j]=0;
	}
	for(int i=0;i<m;i++)
		mtx[u[i]][v[i]]=mtx[v[i]][u[i]]=1;
	int mx=m,cnt=m;
	std::uniform_int_distribution<int>r(0,k);
	for(int T=1000000;T>=1;T--)
	{
		if((int)now.size()==p)
		{
			now.clear();
			cnt=m;
			for(int i=1;i<=n;i++)
			{
				for(int j=1;j<=n;j++)
					mtx[i][j]=0;
			}
			for(int i=0;i<m;i++)
				mtx[u[i]][v[i]]=mtx[v[i]][u[i]]=1;
		}
		std::shuffle(a+1,a+1+n,rnd);
		int tcnt=cnt;
		for(int i=1;i<=k;i++)
		{
			for(int j=1;j<i;j++)
			{
				tcnt-=mtx[a[i]][a[j]];
				mtx[a[i]][a[j]]^=1;
				mtx[a[j]][a[i]]^=1;
				tcnt+=mtx[a[i]][a[j]];
			}
		}
		int t=r(rnd);
		if(cnt<tcnt||t*t>cnt-tcnt)
		{
			cnt=tcnt;
			now.push_back({});
			for(int i=1;i<=k;i++)
				now.back().push_back(a[i]);
			if(mx<cnt)
			{
				mx=cnt;
				re=now;
			}
		}
		else
		{
			for(int i=1;i<=k;i++)
			{
				for(int j=1;j<i;j++)
				{
					tcnt-=mtx[a[i]][a[j]];
					mtx[a[i]][a[j]]^=1;
					mtx[a[j]][a[i]]^=1;
					tcnt+=mtx[a[i]][a[j]];
				}
			}
		}
	}
	report(mx);
	for(std::vector<int>&t:re)
		invert(t);
}
