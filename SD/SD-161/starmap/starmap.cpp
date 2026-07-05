#include "starmap.h"
int a[1009][1009];
std::vector<std::vector<int> >e;
std::vector<int>f;
void init(int c, int t) 
{
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) 
{
	int las=0;
	for(int i=0;i<u.size();i++)
	{
		a[u[i]][v[i]]=1;
		a[v[i]][u[i]]=1;
	}
	for(int i=1;i<=n;i++)
	{
		for(int j=i+1;j<=n;j++)
		{
			if(a[i][j]==0)
			{
				las++;
				f.clear();
				f.push_back(i);
				f.push_back(j);
				e.push_back(f);
			}
		}
	}
	if(las>k*p)
	{
		las=k*p;
	}
//	las=min(las,k*p);
	report(las+m);
	for(int i=1;i<=las;i++)
	{
		invert(e[i-1]);
	}
	e.clear();
	f.clear();
	for(int i=0;i<=n+1;i++)
	{
		for(int j=0;j<=n+1;j++)
		{
			a[i][j]=0;
		}
	}
	return ;
//    report(6);
//    invert(std::vector<int>{1, 3});
//    invert(std::vector<int>{1, 4});
//    invert(std::vector<int>{2, 4});
//    invert(std::vector<int>{3, 4});
}
