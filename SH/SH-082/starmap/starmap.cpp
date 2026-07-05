#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=a;i<=b;i++)
int cc;
void init(int c, int t) {
	cc=c;
    return;
}
const int mxn=(1<<28)+3;
bool b[mxn];
int nn,kk;
int ff[30][30];
int f(int x,int y)
{
	return ff[x][y];
}
bool tp[30];
int enc(bool x[])
{
	int ans=0;
	for(int i=nn*(nn-1)/2;i>=0;i--)
	{
		if(x[i]) ans=ans*2+1;
		else ans=ans*2;
	}
	return ans;
}
int rmx;
int c[30];
vector<int> nw;
int pr[mxn];
void dfs(int x,int lst)
{
	if(x>kk)
	{
		int xr=0,lt=0;
		rep(j,1,kk)
		{
			rep(k,j+1,kk)
			{
				xr^=(1<<f(c[j],c[k]));
			}
			lt^=(1<<c[j]);
		}
		//cout<<xr<<endl;
		vector<int> tp;
		for(auto i:nw)
		{
			if(!b[xr^i])
			{
				b[xr^i]=1;
				tp.push_back(xr^i);
				//lst[xr^i]=
				pr[xr^i]=lt;
			}
		}
		for(auto i:tp) nw.push_back(i);
		return;
	}
	rep(i,lst+1,nn)
	{
		c[x]=i;
		dfs(x+1,i);
		c[x]=0;
	}
}
void out(int x)
{
	if(pr[x]==-1) return;
	vector<int> tp;
	int p=pr[x];
	rep(i,1,nn)
	{
		if(p&(1<<i)) tp.push_back(i);
	}
	//for(auto i:tp) cout<<i<<" ";
	//cout<<endl;
	invert(tp);
	int xr=0;
		rep(j,0,kk-1)
		{
			rep(k,j+1,kk-1)
			{
				xr^=(1<<f(tp[j],tp[k]));
			}
		}
	x^=xr;
	out(x);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
		if(cc>=1&&cc<=2)
		{
				nn=n;kk=k;
		nw.clear();
		rmx=(1<<(n*(n-1)/2));
		memset(tp,0,sizeof(tp));
		memset(b,0,sizeof(b));
		memset(c,0,sizeof(c));
		memset(pr,0,sizeof(pr));
		memset(ff,0,sizeof(ff));
		int ct=0;
		rep(i,1,n)
		{
			rep(j,i+1,n)
			{
				ff[i][j]=ct;
				++ct;
			}
		}
		for(int i=0;i<=m-1;i++) tp[f(u[i],v[i])]=1;
		b[enc(tp)]=1;
		pr[enc(tp)]=-1;
		//cout<<enc(tp)<<endl;
		nw.push_back(enc(tp));
		dfs(1,0);
		int ans=0;
		int ni=0;
		rep(i,0,rmx-1)
		{
			if(b[i])
			{
				int p=__builtin_popcount(i);
				if(p>ans) ans=p,ni=i;
			}
		}
		report(ans);
		out(ni);
		}
		int pp=k*(k-1)/2;
		if(pp%2==1)report(n*(n-1)/2);
		else
		{
			if((n*(n-1)/2)%2==m%2) report(n*(n-1)/2);
			else report(n*(n-1)/2-1);
		}
}
