#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL N=5005,NN=1551,MOD=998244353;
LL n,c,T;
vector<LL>G[N];
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	while(T--)
	{
		scanf("%lld",&n);
		LL flag=1;
		for(int i=1;i<n;i++)
		{
			LL u,v;
			scanf("%lld%lld",&u,&v);
			G[u].push_back(v);
			G[v].push_back(u);
			if(u!=i||v!=i+1)flag=0;
		}
		if(flag)
		{
			printf("0\n");
			continue;
		}
	}
	return 0;
}
