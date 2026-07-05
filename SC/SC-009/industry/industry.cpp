// @Mindeveloped at sslz, 2026/3/8
// I'm about to leave OI now.
// Thanks to everyone who supported me the whole journey. Your work is greatly appreciated.
// Thanks to the problemsetters for setting the 6 last ever problems I would be solving of my entire career. I enjoyed all of them.
// Farewell & GL
//
#include<bits/stdc++.h>
#define F(i,x,y) for (int i=(x);i<=(y);i++)
#define R(i,x,y) for (int i=(x);i>=(y);i--)
using namespace std;

const int N=5005;
int n,m,rnk[N][N];
vector<int> g[N];
struct node {
	string val;
	int id;
} tmp[N];
void dfs (int x,int f) {
	tmp[x].val="2";
	tmp[x].id=x;
	vector<string> cur;
	for (int i:g[x]) {
		if (i==f) continue;
		dfs (i,x);
		cur.push_back (tmp[i].val);
	}
	sort (cur.rbegin(),cur.rend ());
	for (const string &s: cur) tmp[x].val+=s;
	tmp[x].val+="1";
}
int main () {
	freopen ("industry.in","r",stdin);
	freopen ("industry.out","w",stdout);
	ios::sync_with_stdio (0);
	cin.tie (0); 
	int testid;
	cin>>testid;
	cin>>n;
	int x,y;
	F(i,1,n-1) {
		cin>>x>>y;
		g[x].push_back (y);
		g[y].push_back (x);
	}
	F(i,1,n) {
		dfs (i,0);
		sort (tmp+1,tmp+n+1,[](const node&x, const node&y) {
			return x.val>y.val;
		});
		F(j,1,n) {
			if (j>1&&tmp[j].val==tmp[j-1].val) rnk[i][tmp[j].id]=rnk[i][tmp[j-1].id];
			else rnk[i][tmp[j].id]=j;
		}
	}
	cin>>m;
	int s,t,ox,oy,r;
	while (m--) {
		cin>>s>>t>>ox>>oy>>r;
		if (rnk[s][t]<=r) cout<<1<<"\n";
		else cout<<0<<"\n";
	}
	return 0;
}