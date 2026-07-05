#include <bits/stdc++.h>
using namespace std;

#define vi vector<int>
#define pb push_back
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define per(i,r,l) for(int i=r;i>=l;--i)

const int M = 20;
const int N = 1e5 + 10;;

int dep[N];
vi e[N], e1[N];
int c, n, m, rt, f[N][20], rk[M][M];

void dfs(int u, int fa) {
	f[u][0]=fa;
	dep[u]=dep[fa]+1;
	rep(i,1,18) f[u][i]=f[f[u][i-1]][i-1];
	for (auto v : e[u]) if (v != fa) dfs(v,u); 
}

int FFF(int s, int t) {
	if(s==rt) return (t==rt?1:2);
	if(s==t) return 1;
	if(t==rt) return 2;
	return 3;
}

int lca(int u, int v) {
	if (dep[u] < dep[v]) swap(u,v);
	per(i,18,0)
		if(dep[f[u][i]] >= dep[v]) u=f[u][i];
	if (u==v) return u;
	per(i,18,0) if (f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
	return f[u][0]; 
}

//vi A[N]; 
//
//void dfs1(int u, int fa) {
//	for (auto v : e[u]) {
//		if (v != fa) dfs1(v, u), e1[v].pb(u), in[u]++;
//	}
//}
//
//int cmp(int u, int v) {
//	int p=A[u].size(), q=A[v].size();
//	rep(i,0,min(p,q)-1) {
//		if(A[u][i]==A[v][i]) continue ;
//		if (A[u][i] < A[v][i]) return 0;
//		else return 1;
//	}
//	if(p==q) return 2;
//	if(p>q) return 1;
//	return 0; 
//}
//
//void sol(int rt) {
//	rep(i,1,n) A[i].clear(), e1[i].clear(); 
//	dfs1(rt,0);
//	set<int>s;
//	rep(i,1,n) if (!in[i]) s.insert(i);
//	int cnt=0, c=0;
//	while(s.size()) {
//		vi x;
//		int u=(*s.begin());
//		for (auto v : s) {
//			if(cmp(v,u) == 1) u=v;
//		}
//		for (auto v : s)
//			if (cmp(v, u) == 2) x.pb(v);
//		for (auto u : x) {
//			rk[rt][u]=++c; s.erase(u);
//			for (auto v : e1[u]) {
//				in[v]--;
//				A[v].pb(c);
//				if(!in[v]) {
//					reverse(A[v].begin(), A[v].end());
//					s.pb(v);
//				} 
//			}
//		}
//	}
//}

//vi path(int s, int t) {
//	if(dep[s]<dep[t]) swap(s,t);
//	while(dep[)
//}

void Mainsolve() {
	cin>>c>>n;
	rep(i,1,n-1) {
		int u,v;cin>>u>>v;
		e[u].pb(v); e[v].pb(u); 
	}
	if(c==1) {
		rep(i,1,n) if(e[i].size()>1) rt=i;
		cin>>m;
		while(m--) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			vi S, T;
			if(ox==0) S.pb(s); else {
				if(s==t) S.pb(s);
				else if(s==rt||t==rt) S.pb(rt), S.pb(s+t-rt);
				else S.pb(s), S.pb(t), S.pb(rt);
			}
			if(oy==0) T.pb(t); else {
				if(s==t) T.pb(s);
				else if(s==rt||t==rt) T.pb(rt), T.pb(s+t-rt);
				else T.pb(s), T.pb(t), T.pb(rt);
			}
			int sum = 0;
			for (auto u : S)
				for (auto v : T)
					sum += (FFF(u, v) <= r);
			cout << sum << "\n"; 
		}
		return ;
	} else if (c==2) {
		dfs(1,0);
		cin>>m;
		while(m--) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			if (ox+oy==0) {
				cout << (s==t) << "\n";
			} else if (ox+oy==1) {
				cout << "1\n";
			} else {
				int l = lca(s, t);
				cout << dep[s]+dep[t]-2*dep[l]+1 << "\n";
			}
		}
	}
//	else {
//		rep(i,1,n) sol(i);
//		dfs(1,0);
//		cin>>m;
//		while(m--) {
//			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
//			vi S;
//			if(ox==0) S.pb(s); else S=pth(s,t);
//			if(oy==0) T.pb(t); else T=pth(s,t);
//			int sum=0;
//			for (auto u : S)
//				for (auto v : T)
//					sum += (rk[u][v] <= r);
//			cout << sum << "\n";
//		} 
//	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	
	Mainsolve();
	return 0;
}
