#include "perm.h"
#include<bits/stdc++.h>

using namespace std;

#define rep(i,s,t) for(long long i=(s);i<=(t);++i) 
#define per(i,t,s) for(long long i=(t);i>=(s);--i)
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define mtp make_tuple
#define fi first
#define se second
#define db cerr<<"now is:"<<__FUNCTION__<<" on line "<<__LINE__<<'\n' 
#define debug cerr<<"now is:"<<__FUNCTION__<<" on line "<<__LINE__<<'\n' 

template<typename T> void _fpr(T v){cerr<<v<<'\n';} 
template<typename T,typename... Args> void _fpr(T v,Args... args){cerr<<v<<' ';_fpr(args...);}
#define fpr(...) cerr<<"[on line "<<__LINE__<<"] ",_fpr(__VA_ARGS__)

bool Mst;

using LL = long long;
using LD = long double;
using pii = pair<int,int>;
using tiii = tuple<int,int,int>;
using vi = vector<int>;

void init(int c,int t)
{
	
}

std::vector<int> perm(int n)
{
	vector<int> suf(n+2,0),pre(n+2,0),maxn(n+2,0),val(n+2,0);
	vector<bool> isok(n+2,false);
	
	bool tt1=false;
	int sufid=0;
	per(i,n-2,0)
	{
		if(!tt1) suf[i+1]=query(0,i);
		else suf[i+1]=0; 
		
		if(!tt1&&suf[i+1]==0) tt1=true,sufid=i+1;
	}
	if(!tt1) sufid=0;
	suf[0]=0;
	
	bool tt2=false;
	rep(i,1,n-1)
	{
		if(i-1>=sufid) tt2=true;
		
		if(!tt2) pre[i-1]=query(i,n-1);
		else pre[i-1]=0;
		
		if(pre[i-1]==0) tt2=true;
	}
	pre[n-1]=0;
	
	rep(i,0,n-1)
	{
		if(i==0||pre[i]!=pre[i-1])
		{
			isok[i]=true;
			val[i]=pre[i];
		}
		else
		{
			maxn[i]=max(maxn[i],pre[i]);
		}
	}
	
	per(i,n-1,0)
	{
		if(i==n-1||suf[i]!=suf[i+1])
		{
			isok[i]=true;
			val[i]=suf[i];
		}
		else
		{
			maxn[i]=max(maxn[i],suf[i]);
		}
	}
	
	vector<int> mem1;
	vector<bool> vis(n+2);
	
	rep(i,0,n-1) 
	{
		if(isok[i]) vis[val[i]]=true;
	}
	
	rep(i,0,n-1) if(!vis[i]) mem1.eb(i);
	
	vector<pii> mem2;
	
	rep(i,0,n-1) 
	{
		if(!isok[i]) mem2.eb(maxn[i],i);
	}
	
	sort(mem2.begin(),mem2.end());
	
	if(mem1.size()!=mem2.size()) cerr<<"w-----\n";
	
	rep(i,0,int(mem1.size())-1)
	{
		val[mem2[i].se]=mem1[i];
	}
	
	vector<int> ans(n);
	
	rep(i,0,n-1) ans[i]=val[i];
	
	return ans;
}
