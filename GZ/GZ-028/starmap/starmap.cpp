#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

#define x first
#define y second
#define mp make_pair
#define pb emplace_back
#define upb upper_bound
#define lowb lower_bound
#define gmx(a,b) (a=max(a,b))
#define gmn(a,b) (a=min(a,b))
#define siz(x) ((int)x.size())
#define all(x) x.begin(),x.end()
#define fil(a,x) memset(a,x,sizeof(a))
#define ppcnt(x) __builtin_popcount(x)
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)

/*
*/

typedef long long LL;
typedef unsigned long long ull;
typedef pair<int,int> PII;
typedef vector<int> VI;
typedef set<int>::iterator iter;
const int N=510;

int sid;
int n,m,k,p;
int g[N][N];

void init(int c, int t) {
	sid=c;
    return;
}
namespace sub2 {
	vector<VI> ans;
	void solve() {
		ans.clear();
		rep(i,1,n-1) rep(j,i+1,n-1) if(!g[i][j]) {
			ans.pb(VI{i,j,n}),g[i][j]=g[j][i]=1,++m;
			g[i][n]^=1,g[n][i]^=1,g[n][j]^=1,g[j][n]^=1;
		}
		rep(u,1,n) {
			for(int i=1,x=0;i<=n;i++) if(i!=u) {
				if(!g[i][u]) {
					if(!x) x=i;
					else {
						ans.pb(VI{x,i,u}),x=0;
						g[x][i]^=1,g[i][x]^=1;
						g[u][x]^=1,g[x][u]^=1;
						g[u][i]^=1,g[i][u]^=1;				
					}
				}
			}
		}
		m=0;
		rep(i,1,n) rep(j,i+1,n) m+=g[i][j];
		report(m);
		for(VI t:ans) invert(t);
	}
}
namespace sub1 {
	const int M=(1<<28)+10;
	int cur;
	bitset<M> st,tmp;
	int id[20][20];
	vector<PII> get(int n,int k) {
		vector<PII> base;
		st.reset(),tmp.reset(),st[cur]=1;
		rep(i,0,(1<<n)-1) if(ppcnt(i)==k) {
			int s=0;
			rep(x,0,n-1) if(i>>x&1) rep(y,x+1,n-1) if(i>>y&1) s|=1<<id[x][y];
			if(!st[s^cur]) {
				base.pb(s,i);
				for(int o=st._Find_first();o<siz(tmp);o=st._Find_next(o)) tmp[o^s]=1;
				st|=tmp;
			}
		}
		return base;
	}
	void solve() {
		int tot=0; cur=0;
		rep(i,0,n-1) rep(j,i+1,n-1) id[i][j]=tot++;
		rep(i,0,n-1) rep(j,i+1,n-1) if(g[i+1][j+1]) cur|=1<<id[i][j];
		vector<PII> base=get(n,k);
		int res=0,m;
		for(int o=st._Find_first();o<siz(tmp);o=st._Find_next(o)) 
			if(ppcnt(o)>ppcnt(res)) res=o;
		sort(base.begin(),base.end()),reverse(base.begin(),base.end());
		m=ppcnt(res),res^=cur;
		VI ans;
		for(PII t:base) if((res^t.x)<res) res^=t.x,ans.pb(t.y);
		report(m);
		for(int x:ans) {
			VI tmp;
			rep(i,0,n-1) if(x>>i&1) tmp.pb(i+1);
			invert(tmp);
		}
	}
}
void starmap(int n_, int m_, int k_, int p_, std::vector<int> u, std::vector<int> v) {
	n=n_,m=m_,k=k_,p=p_;
	rep(i,1,n) rep(j,1,n) g[i][j]=0;
	rep(i,0,m-1) g[u[i]][v[i]]=g[v[i]][u[i]]=1;
	if(sid>=5 && sid<=7) sub2::solve();
	else sub1::solve();
}
