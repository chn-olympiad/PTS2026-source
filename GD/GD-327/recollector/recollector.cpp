#include<bits/stdc++.h>
#define LL long long
#define rep(i,a,b,g) for(LL i=a;i<=b;i+=g)
#define repn(i,a,b,g) for(LL i=a;i<b;i+=g)
#define MOD 998244353
#define pll pair<LL,LL>
#define mkp(x,y) make_pair(x,y)
using namespace std;
LL n,su[5010],tg[5010];
vector<LL>e[5010];
vector<pair<pll,pll>>a[5010],ff;
LL ksm(LL a,LL b)
{
	LL res=1;
	while(b)
	{
		if(b&1)res=res*a%MOD;
		a=a*a%MOD;
		b>>=1;
	}
	return res;
}
vector<LL>tt;
void sol(LL u,LL x)
{
	if(x==tt.size())
	{
		LL res=0,p=1;
		for(pair<pll,pll> i:ff)
		{
			res+=i.first.second;
			res%=MOD;
			p*=i.first.first;
			p%=MOD;
		}
		res=ksm(res,MOD-2)*p%MOD;
		for(pair<pll,pll> i:ff)
		{
			a[u].push_back(mkp(mkp(res*i.first.second%MOD,i.first.second+1),mkp(i.second.first,i.second.second)));
		}
		return;
	}
	LL o=0;
	for(pair<pll,pll> i:a[tt[x]])
	{
		ff.emplace_back(mkp(mkp(i.first.first,i.first.second),mkp(tt[x],o++)));
		sol(u,x+1);
		ff.pop_back();
	}
}
void dfs1(LL u,LL f)
{
	if(u!=1)su[u]=su[f]+1;
	for(LL v:e[u])
	{
		if(v==f)continue;
		dfs1(v,u);
	}
	tt.clear();
	for(LL v:e[u])
	{
		if(v==f)continue;
		tt.emplace_back(v);
	}
	if(!tt.size())
	{
		a[u].push_back(mkp(mkp(1,1),mkp(0,1145141919810)));
		return;
	}
	ff.clear();
	sol(u,0);
}
void dfs2(LL u,LL f)
{
	pair<pll,pll> j;
	for(pair<pll,pll> i:a[u])
	{
		tg[i.second.first]+=(MOD-i.first.first);
		tg[i.second.first]%=MOD;
	}
	for(LL v:e[u])
	{
		if(v==f)continue;
		dfs2(v,u);
	}
}
void dfs3(LL u,LL f)
{
	tg[u]+=tg[f];
	tg[u]%=MOD;
	su[u]+=tg[u];
	su[u]%=MOD;
//	cout<<u<<'+'<<tg[u]<<endl;
	for(LL v:e[u])
	{
		if(v==f)continue;
		dfs3(v,u);
	}
}
void sol()
{
	scanf("%lld",&n);
	rep(i,1,n,1)
	{
		e[i].clear();
		a[i].clear();
		su[i]=tg[i]=0;
	}
	LL u,v;
	repn(i,1,n,1)
	{
		scanf("%lld%lld",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs1(1,0);
	dfs2(1,0);
	tg[0]=0;
	dfs3(1,0);
	LL res=0;
//	rep(i,1,n,1)
//	{
//		cout<<i<<':'<<endl;
//		for(pair<pll,pll> j:a[i])
//		{
//			cout<<j.first.first<<','<<j.first.second<<'|'<<j.second.first<<','<<j.second.second<<endl;
//		}
//	}
	rep(i,1,n,1)
	{
//		cout<<i<<':'<<su[i]<<endl;
		res+=su[i];
		res%=MOD;
	}
	printf("%lld\n",res);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	LL T;
	scanf("%lld",&T);
	scanf("%lld",&T);
	while(T--)sol();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
