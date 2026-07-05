#include <bits/stdc++.h>
#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> ppp(n);
	int a[1010][1010];
	for(int i=1;i<=n;i++)
	{
		for(int j=i+1;j<=n;j++)
		{
			a[i][j]=query(i,j);
		}
	}
	int minn=1000;
	for(int i=1;i<=n;i++)
	{
		if(a[i][n]<minn) ppp[std::max(1,i-1)]=a[i][n];
		minn=std::min(a[i][n],minn);
	}
	minn=1000;
	for(int i=n;i>=1;i--)
	{
		if(a[1][i]<minn) ppp[std::min(i+1,n)]=a[1][i];
		minn=std::min(a[1][i],minn);
	}
    return ppp;
}






/*
ccf ni zhen shi zhe ge 
qu nian yi dao jiao hu ti mei you 
jin nian yi xia zheng chu lai san dao
ni xing 
ni shi zhe ge

 ___
|  |
|  |____
|   ____| 
|   ____|
|   ____|
|_______|

wo zhen * le
hao bu rong yi lai can jia yi ci sheng xuan,wu wu wu
wo zhen jiu ming!!!!!!!!!!!!!
*/
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall recall
//recall recall recall recall recall recall recall recall recall recall recall recall recall call
