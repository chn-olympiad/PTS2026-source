#include "starmap.h"
std::vector<int>ans[200010];
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) 
{
	bool mp[510][510]={};
	for(int i=0;i<m;i++)
		mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
	std::vector<int>vec;
	for(int s=0;s<(1<<n);s++)
		if(__builtin_popcount(s)==k)	vec.push_back(s);
	int res=0;
	while(res<p)
	{
		ans[res].clear();
		int ss=-1,mn=k*(k-1)/2;
		for(int s:vec)
		{
			int tot=0;
			for(int i=1;i<=n;i++)
				for(int j=1;j<=n;j++)
					if(((s>>i-1)&1)&&((s>>j-1)&1)&&mp[i][j])	tot++;
			if(mn>tot)	mn=tot,ss=s;
		}
		if(mn==k*(k-1)/2)	break;
		for(int i=1;i<=n;i++)
			if((ss>>i-1)&1)
				ans[res].push_back(i);
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(((ss>>i-1)&1)&&((ss>>j-1)&1))	mp[i][j]=mp[j][i]=(!mp[i][j]);
		res++;
	}
	int tot=0;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			if(mp[i][j])	tot++;
    report(tot);
    for(int i=0;i<res;i++)
    	invert(ans[i]);
}