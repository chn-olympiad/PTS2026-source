#include "starmap.h"

void init(int c, int t) {
    return;
}

int ma[510][510],n,m,k,p,top=1;
std::vector<int>chose[50010];

void pre(int x,int now)
{
	if(x>k)
	{
		if(top<50000)
		{
			chose[top+1].push_back(-1);
			for(int i=1;i<=k;i++)
				chose[top+1].push_back(chose[top][i]);
		}
		
		top++;
		return;	
	}
	
	for(int i=now+1;i<=n-(k-x);i++)
	{
		if(top<50000)
			chose[top][x] = i;
		pre(x+1,i);
	}
}

int a[510],ans[510],mx;

int fx(int s,int x)
{
	for(int j=1;j<k;j++)
	{
		for(int jj=1;jj<=k;jj++)
		{
			int p1 = chose[x][j] , p2 = chose[x][jj];
			if(ma[p1][p2] || ma[p2][p1])
			{
				ma[p1][p2] = ma[p2][p1] = 0;
				s--;
			}
			else
			{
				ma[p1][p2] = ma[p2][p1] = 1;
				s++;
			}
		}
	}
	return s;
}

void dfs(int x,int s)
{
	if(x>p)
	{
		if(s>mx)
		{
			mx = s;
			for(int i=1;i<=p;i++)
				ans[i] = a[i];
		}
		return ;
	}
	for(int i=1;i<top;i++)
	{
		a[x] = i;
		s = fx(s,i);
		
		dfs(x+1,s);
		s = fx(s,i);
	}
}

void starmap(int nn, int mm, int kk, int pp, std::vector<int> u , std::vector<int> v)
{
	n = nn , m = mm , k = kk , p = pp;
	
	for(int i=0;i<=n;i++)
		chose[top].push_back(-1);
	
    for(int i=0;i<m;i++)
    	ma[u[i]][v[i]] = ma[v[i]][u[i]] = 1;
    	
    pre(1,0);
    
	mx = 0;
	dfs(1,m);
	
	report(mx);
	
	for(int i=1;i<=p;i++)
		invert(chose[ans[i]]);
		
	return;
}
