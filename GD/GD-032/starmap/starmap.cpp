#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using PII=pair<int,int>;
using VI=vector<int>;
#define PB emplace_back
#define PPB pop_back
#define ALL(x) x.begin(),x.end()
#define MP make_pair
#define fi first
#define se second
#define endl '\n'

#include "starmap.h"


void init(int SUB,int _)
{

}

void starmap(int n,int m,int k,int p,vector<int> U,vector<int> V)
{
	vector<vector<bool>> g(n+1,vector<bool>(n+1,1));
	VI deg(n+1);

	for(int i=1;i<=n;i++)g[i][i]=0;
	for(int i=0;i<m;i++)g[U[i]][V[i]]=g[V[i]][U[i]]=0;

	int res;
	if(k&1)
	{
		int odd=0,sdiv=0;
		for(int i=1;i<=n;i++)
		{
			int cur=0;
			for(int j=1;j<=n;j++)cur+=g[i][j];
			odd+=cur&1,sdiv+=cur>>1;
			deg[i]=cur;
		}
		res=(odd+(!(k&2)&&(sdiv&1)?odd?2:6:0))>>1;
	}
	else if(k&2)res=0;
	else res=(n*(n-1)/2-m)&1;
	report(n*(n-1)/2-res);


	auto op=[&](const VI &v){if(p)p--,invert(v);};
	auto x=[&](int a,int b)
	{
		if(g[a][b])g[a][b]=g[b][a]=0,deg[a]--,deg[b]--;
		else g[a][b]=g[b][a]=1,deg[a]++,deg[b]++;
	};

	if(k==3)
	{
		while(1)
		{
			bool ok=0;
			for(int i=1;i<=n;i++)
				if(deg[i]>=2)
				{
					VI f;
					for(int j=1;j<=n&&f.size()<2;j++)
						if(g[i][j])f.PB(j);
					op({i,f[0],f[1]});
					x(i,f[0]),x(i,f[1]),x(f[0],f[1]);
					ok=1;
					break;
				}
			if(!ok)return;
		}
	}
}