#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
#define mp make_pair
#define pb emplace_back
#define sz(v) (int)((v).size())
#define ALL(v) (v).begin(),(v).end()
#define rALL(v) (v).rbegin(),(v).rend()
#define srt(v) sort(ALL(v))
#define rsrt(v) sort(rALL(v))
#define uni(v) (v).resize(unique(ALL(v))-(v).begin())
#define lb(v,x) (int)(lower_bound(ALL(v),(x))-(v).begin())
#define ub(v,x) (int)(upper_bound(ALL(v),(x))-(v).begin())
#define inf 0x3f3f3f3f
using ll=long long;
using ull=unsigned long long;
using i128=__int128_t;
using pii=pair<int,int>;
using pll=pair<ll,ll>;
using ld=long double;
using db=double;
void init(int c,int t){}
namespace
{
	vector<int> ml,mr;
	int varn;
	void init(int n)
	{
		varn=n;
		ml=mr=vector<int>(n,-1);
	}
	int my_query(int l,int r)
	{
		if(!l)
		{
			if(~ml[r]) return ml[r];
			return ml[r]=query(l,r);
		}
		if(r==varn-1)
		{
			if(~mr[l]) return mr[l];
			return mr[l]=query(l,r);
		}
		return query(l,r);
	}
}
vector<int> perm(int n)
{
	#define query my_query
	init(n);
	vector<int> ans(n);
	int p0=0;
	while(p0<n-1&&query(p0+1,n-1)) p0++;
	vector<int> res(n);
	for(int i=p0+1;i<n-1;i++)
		res[i]=query(0,i);
	for(int i=p0-1;i;i--)
		res[i]=query(i,n-1);
	if(p0) res[0]=n;
	if(p0<n-1) res[n-1]=n;
	vector<int> vl(n),vr(n,n-1);
	if(p0)
		res[p0]=query(0,p0);
	else
		res[p0]=1;
	vector<pii> vec;
	for(int i=p0+1;i<n;i++)
		if(res[i]!=res[i-1])
		{
			ans[i]=res[i-1];
			vec.pb(res[i-1],i);
		}
	if(p0<n-1)
		res[p0]=query(p0,n-1);
	else
		res[p0]=1;
	for(int i=p0-1;i>=0;i--)
		if(res[i]!=res[i+1])
		{
			ans[i]=res[i+1];
			vec.pb(res[i+1],i);
		}
	srt(vec);
	int cl=p0,cr=p0;
	int lst=0;
	for(auto pr:vec)
	{
		int v=pr.first;
		int p=pr.second;
		for(int i=lst+1;i<v;i++)
		{
			vl[i]=max(vl[i],cl);
			vr[i]=min(vr[i],cr);
		}
		lst=v;
		cl=min(cl,p);
		cr=max(cr,p);
	}
	vector<int> fa(n+1);
	for(int i=0;i<=n;i++) fa[i]=i;
	auto anc=[&](int x)
	{
		while(fa[x]!=x) x=fa[x]=fa[fa[x]];
		return x;
	};
	fa[p0]=p0+1;
	vector<int> vis(n);
	vis[0]=1;
	for(int i=0;i<n;i++)
		if(ans[i])
		{
			fa[i]=i+1;
			vis[ans[i]]=1;
		}
	for(int i=0;i<n;i++)
		if(!vis[i])
		{
			int x=anc(vl[i]);
			assert(x<=vr[i]);
			fa[x]=x+1;
			vis[i]=1;
			ans[x]=i;
		}
	return ans;
	#undef query
}