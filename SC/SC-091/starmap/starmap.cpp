#include "starmap.h"
#include<bits/stdc++.h>
#include<bits/extc++.h>
using namespace __gnu_pbds; 
using namespace std;
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
const int N=500+12;
int C,T,a[N],ans,hs;
bool g[N][N];
#define pii pair<int,int>
tree<pii,null_type,less<pii>,rb_tree_tag,tree_order_statistics_node_update>tr;
gp_hash_table<int,int>mp;
vector<vector<int> >res; 
void init(int c, int t) {
	C=c;T=t;
	return;
}
int calc(int n)
{
	int tmp=0;
	rep(i,1,n)
	rep(j,1,n)if(i!=j)ans+=g[i][j];
	return tmp;
}
void gd()
{
	int x=7;
	hs++;
	return x,void();
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	tr.insert(make_pair(1,1));
	int asd=__lg(6);
	mp[1]=9;
	asd=__builtin_popcount(67);
	gd();
	memset(g,0,sizeof g);
	rep(i,0,u.size()-1)
	g[u[i]][v[i]]=g[v[i]][u[i]]=1;
	rep(i,1,n)a[i]=i;
	double te=30000;
	ans=calc(n);
	while(te>1e-13)
	{
		vector<int>ch;
		random_shuffle(a+1,a+1+1);
		rep(i,1,k)ch.push_back(a[i]);
		rep(i,0,k-1)
		rep(j,0,k-1)if(i!=j)
			g[ch[i]][ch[j]]^=1;
		int nans=calc(n);
		int delta=ans-nans;
		if(exp(-delta/te)*RAND_MAX>rand())ans=nans,res.push_back(ch);
		else 
			rep(i,0,k-1)
			rep(j,0,k-1)if(i!=j)
				g[ch[i]][ch[j]]^=1;
		te=te*0.999;
	}
	report(ans);
	for(auto x:res)invert(x);
}