#include<bits/stdc++.h>
#define pb push_back
#define eb emplace_back
#define pii pair<int,int>
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define Rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=2e5+10;

int n,m,a[N];
vector<int> e[N];
mt19937 rnd(time(0));
signed main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c;cin>>c;
	cin>>n;
	rep(i,1,n-1) {
		int u,v;cin>>u>>v;
		e[u].eb(v),e[v].eb(u);
	}
	cin>>m;
	while (m--) {
		int s,t,x,y,r;
		cin>>s>>t>>x>>y>>r;
		cout<<(rnd())<<endl;
	}
	return (0-0);
}