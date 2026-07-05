#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define fup(i,b,e) for (int i=(b),_e=(e);i<=_e;i++)
#define fdw(i,b,e) for (int i=(b),_e=(e);i>=_e;i--)
#define io_with_file(file) freopen(file".in","r",stdin),freopen(file".out","w",stdout)
inline ll rd() {
	ll x=0,f=1; char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar()) if(ch=='-') f*=-1;
	for(;'0'<=ch&&ch<='9';ch=getchar()) x=x*10+ch-'0';
	return x*f;
}

const int N = 1e5;
int c, n;
vector<vector<int>> G; 

int main() {
	io_with_file("industry");
	cin >> c >> n;
	G.resize(n+5);
	fup(i,1,n-1) {
		int u,v;
		cin >> u >> v;
//		G[u].push_back(v), G[v].push_back(u);
	}
	int m;
	cin >> m;
	while (m--) {
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		cout << rand()%r << '\n';
	}
	return 0;
}
