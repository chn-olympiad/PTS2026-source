#include "starmap.h"
void init(int c, int t) {
    return;
}
bool bz[505][505];
int ans[505][505],l[505],kk,anss,mx;
void dfs(int o,int n,int k,int num,int w)
{
	if(n-o+1<k) return ;
	if(o>n)
	{
		if(anss<num)
		{
			anss=num;
			for(int i=1;i<=kk;i++) ans[w][i]=l[i];
		}
		return ;
	}
	dfs(o+1,n,k,num,w);
	if(k==0) return ;
	l[k]=o;
	for(int i=k+1;i<=kk;i++) num+=bz[o][l[i]]?-1:1;
	dfs(o+1,n,k-1,num,w);
	for(int i=k+1;i<=kk;i++) num-=bz[o][l[i]]?-1:1;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i=0;i<n;i++)for(int j=0;j<n;j++) bz[i][j]=0;
    	
    for(int i=0;i<m;i++)
    {
    	bz[u[i]][v[i]]=bz[v[i]][u[i]]=1;
	}
	kk=k;mx=m;
	int oo=0;
	for(int i=1;i<=p;i++)
	{
		anss=-1e9;
		dfs(1,n,k,0,i);
		if(anss>=0)
		{
			mx+=anss;
			oo=i;
			for(int j=1;j<=k;j++)
			{
				for(int jj=1;jj<=k;jj++) bz[ans[i][j]][ans[i][jj]]^=1;
			}
		}
		else break;
	}
	report(mx);
	for(int i=1;i<=oo;i++)
	{
		std::vector<int>s;
		for(int j=0;j<k;j++) s.push_back(ans[i][j+1]);
		invert(s);
	}
}
