#include<bits/stdc++.h>
#include "starmap.h"
#define rg register int
#define fo(i,l,r) for(rg i=(l);i<=(r);i++)
#define dfo(i,r,l) for(rg i=(r);i>=(l);i--)
#define fe(i,x) for(rg i=hd[x];i;i=nex[i])
#define frein freopen("in.txt","r",stdin)
#define freout freopen("out.txt","w",stdout)
#define fre(p) freopen(#p".in","r",stdin),freopen(#p".out","w",stdout)
#define vi vector<int>
#define eb emplace_back
#define pii pair<int,int>
#define fir first
#define sec second
#define mkp make_pair
#define db double
#define i8 __int128
#define ll long long
#define ull unsigned long long
using namespace std;
const int N=505,M=2e5+5;
int Id;
void init(int C,int T){Id=C;}
bool b[N][N];
struct nd{int x,y;}a[M];int la;
void wk(int x,int y,int u,int v,int n,int k)
{
	vi q,p; 
	if(y==u)
	{
		p.eb(y);
		fo(i,1,n)if(i!=x&&i!=v&&i!=y&&i!=u)
		{
			p.eb(i);
			if(p.size()==k-1)break;
		}
		q.eb(x);for(int x:p)q.eb(x);invert(q);q.clear();
		reverse(p.begin(),p.end());
		for(int x:p)q.eb(x);q.eb(v);invert(q);
	}else{
		p.eb(y);
		fo(i,1,n)if(i!=x&&i!=v&&i!=y&&i!=u)
		{
			p.eb(i);
			if(p.size()==k-2)break;
		}
		p.eb(u);
		q.eb(x);for(int x:p)q.eb(x);invert(q);q.clear();
		for(int x:p)q.eb(x);q.eb(v);invert(q);
	}
}
void starmap(int n,int m,int k,int p,vi u,vi v)
{
	fo(i,1,n)fo(j,1,n)b[i][j]=0;
	fo(i,0,m-1)b[u[i]][v[i]]=b[v[i]][u[i]]=1;
	fo(i,1,n)fo(j,i+1,n)if(b[i][j]==0)a[++la]=nd{i,j};
	report(m+(la/2)*2);
	for(rg i=1;i<la;i+=2)
	{
		wk(a[i].x,a[i].y,a[i+1].x,a[i+1].y,n,k);
	}
}



























