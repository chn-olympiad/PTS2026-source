#include "starmap.h"
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
typedef unsigned long long ull;
typedef long long ll;

void init(int c,int T)
{
	
}
const ull N=510;
ull e[N][N];
ull n,m,k,p;
ull vl[N];
std::vector<std::vector<ull>> res;
bool dfs1(ull p)
{
	if(p>k)
	{
		if(!p) return 1;
		--p;
		std::vector<ull> t(vl+1,vl+k+1);
		res.push_back(t);
		m+=k*(k-1)/2;
		for(ull i(1);i<=k;++i) for(ull j(1);j<=k;++j) if(i!=j) e[vl[i]][vl[j]]^=1;
		return 1;
	}
	for(ull i(vl[p-1]+1);i<=n;++i)
	{
		bool flg=1;
		for(ull j(1);j<p;++j) if(e[vl[j]][i]) { flg=0; break; }
		if(!flg) continue;
		vl[p]=i;
		if(dfs1(p+1)) return 1;
	}
	return 0;
}
bool dfs2(ull p)
{
	if(p>4)
	{
		if(e[vl[4]][vl[1]]) return 0;
		if(p<4) return 1;
		p-=4;
		std::vector<ull> t({vl[1],vl[2]}),t1,t2,t3,t4;
		for(ull i(1);i<=n;++i)
		{
			if(t.size()==k) break;
			if(i==vl[1]||i==vl[2]||i==vl[3]||i==vl[4]) continue;
			t.push_back(i);
		}
		t1=t2=t3=t4=t;
		t1[1]=vl[3];
		t2[1]=vl[4];
		t3[0]=vl[3];
		t4[0]=vl[4];
		res.push_back(t1);
		res.push_back(t2);
		res.push_back(t3);
		res.push_back(t4);
		m+=4;
		e[vl[1]][vl[2]]=e[vl[2]][vl[3]]=e[vl[3]][vl[4]]=e[vl[4]][vl[1]]=1;
		e[vl[2]][vl[1]]=e[vl[3]][vl[2]]=e[vl[4]][vl[3]]=e[vl[1]][vl[4]]=1;
		return 1;
	}
	for(ull i(vl[p-1]+1);i<=n;++i)
	{
		if(e[vl[p-1]][i]) continue;
		vl[p]=i;
		if(dfs2(p+1)) return 1;
	}
	return 0;
}
void starmap(int n0,int m0,int k0,int p0,std::vector<int> u,std::vector<int> v)
{
	n=n0,m=m0,k=k0,p=p0;
	ull s=n,t=n-1;
	for(ull i(0);i<m;++i) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	while(p&&m+k*(k-1)/2<=n*(n-1)/2&&dfs1(1));
	while(p>=4&&m+4<=n*(n-1)/2&&dfs2(1));
	report(m);
	for(auto v:res)
	{
		std::vector<int> tt;
		for(ull x:v) tt.push_back(x);
		invert(tt);
	}
}
/*
use k+1 points, in 2 times, flip s-[k-1] and [k-1]-t
use k+2 points, in 4 times, flip a 4-circle
4k times flip a 2(k+1)-circle

*/
