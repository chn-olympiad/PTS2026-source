#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
#define eb emplace_back
#define rep(i,l,r) for(int i=(l); i<=(r); ++i)
#define rep_(i,l,r) for(int i=(l); i>=(r); --i)
typedef vector<int> vi;
mt19937_64 eng(chrono::high_resolution_clock::now().time_since_epoch().count());
constexpr int N=505;
int cid;
void init(int c,int t) { cid=c; }
int deg[N],id[N],g[N][N],a[100100];
void starmap(int n,int m,int k,int p,vi u,vi v)
{
	if(k==3)
	{
		rep(i,0,n-1) deg[i]=0;
		rep(i,0,n-1) rep(j,0,n-1) g[i][j]=0;
		rep(i,0,m-1)
			--u[i],--v[i],g[u[i]][v[i]]=g[v[i]][u[i]]=1,++deg[u[i]],++deg[v[i]];
		int cnt=0; rep(i,0,n-1) if((n-1-deg[i]&1)) id[++cnt]=i;
		rep(i,1,cnt/2)
			g[id[i*2-1]][id[i*2]]^=1,g[id[i*2]][id[i*2-1]]^=1;
		report(n*(n-1)/2-cnt/2);
		rep(i,0,n-1)
		{
			cnt=0; rep(j,0,n-1) if(i!=j&&!g[i][j]) id[++cnt]=j;
			rep(j,1,cnt/2)
			{
				int x=id[j*2-1],y=id[j*2];
				invert((vi){i+1,x+1,y+1}),g[i][x]^=1,g[x][i]^=1,g[i][y]^=1,g[y][i]^=1,g[x][y]^=1,g[y][x]^=1;
			}
		}
		return;
	}
	if(n<=18)
	{
		rep(i,0,m-1) --u[i],--v[i];
		int cnt=0;
		rep(i,0,(1<<n)-1)
			if(__builtin_popcount(i)==k) a[++cnt]=i;
		int mx=-1; vi ans; int lim=300;
		while(lim--)
		{
			rep(i,0,n-1) rep(j,0,n-1) g[i][j]=0;
			rep(i,0,m-1) g[u[i]][v[i]]=g[v[i]][u[i]]=1;
			int mx2=-1; vi now,ans2;
			rep(i,1,p)
			{
				int tp=-1;
				rep(t,1,10)
				{
					int tp2=a[eng()%cnt+1],nowe2=0;
					rep(x,0,n-1) if(tp2&1<<x)
						rep(y,x+1,n-1) if(tp2&1<<y) nowe2+=g[x][y];
					if(k*(k-1)/2-nowe2>nowe2) { tp=tp2; break; }
				}
				if(tp==-1) continue;
				now.eb(tp);
				rep(x,0,n-1) if(tp&1<<x)
					rep(y,x+1,n-1) if(tp&1<<y) g[x][y]^=1;
				int nowe=0; rep(x,0,n-1) rep(y,x+1,n-1) nowe+=g[x][y];
				if(nowe>mx2) mx2=nowe,ans2=now;
			}
			if(mx2>mx) mx=mx2,ans=ans2;
		}
		report(mx);
		for(int tp:ans)
		{
			vi anss; rep(i,0,n-1) if(tp&1<<i) anss.eb(i+1);
			invert(anss);
		}
		return;
	}
	rep(i,0,n-1) deg[i]=0;
	rep(i,0,n-1) rep(j,0,n-1) g[i][j]=0;
	rep(i,0,m-1)
		--u[i],--v[i],g[u[i]][v[i]]=g[v[i]][u[i]]=1,++deg[u[i]],++deg[v[i]];
	int cnt=0; rep(i,0,n-1) if((n-1-deg[i]&1)) id[++cnt]=i;
	rep(i,1,cnt/2)
		g[id[i*2-1]][id[i*2]]^=1,g[id[i*2]][id[i*2-1]]^=1;
	if(k&1) report(n*(n-1)/2-cnt/2);
	else report(n*(n-1)/2);
}
#undef eb
#undef rep
#undef rep_