#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
using namespace std;
void init(int c, int t) {
    return;
}
ll d[100005];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) 
{
	memset(d,0,sizeof(d));
	for(ll i=0;i<m;++i)++d[u[i]],++d[v[i]];
	ll res=0;
	--k;
	for(ll i=1;i<=n;++i)
	{
		ll ls;
		res+=(ls=(n-1-d[i])/k*k+d[i]);
		ls=n-1-ls;
		if(ls>k-ls)
		{
			res+=(ls-(k-ls));
		}
	}
	report(res/2);
}//考虑 flow
//哥们我真的什么也不会啊/tuu 
//我觉得这他妈给我几个 h 都不会有任何想法
//人事已尽，天命难违 