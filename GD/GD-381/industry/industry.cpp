#include <bits/stdc++.h>
using namespace std;
#define F(i,a,b) for(int i=a; i<=b; ++i)
#define pb push_back
const int N = 1e5+10;
int testid;
int n,m,siz[N];
vector<int> go[N];
void dfs(int u,int fu){
	siz[u] = 1;
	for (auto v:go[u]){
		if (v==fu) continue;
		dfs(v,u);
		siz[u] += siz[v];
	} 
}
void check(int &cnt,int u,int v,int pos,int r){
	if (u == pos){
		if (u == v){
			if (r >= 1) ++cnt;
		} else {
			if (r >= 2) ++cnt;
		}
	} else {
		if (v == u){
			if (r >= 1) ++cnt;
		} else if (v == pos){
			if (r >= 2) ++cnt;
		} else {
			if (r >= 3) ++cnt;
		}
	}
}
void solveA(){
	int pos = -1;
	F(i,1,n) if ((int)go[i].size() == n-1) pos = i;
	cin >> m;
	F(i,1,m){
		int s,t,ox,oy,r;
		cin >> s >> t >> ox >> oy >> r;
		vector<int> vt;
		if (s != pos && t != pos){
			if (s == t) vt.pb(s);
			else vt.pb(s), vt.pb(t), vt.pb(pos);
		} else if (s == pos && t == pos){
			vt.pb(pos);
		} else if (s == pos){
			vt.pb(pos), vt.pb(t);
		} else {
			vt.pb(s), vt.pb(pos);
		}
		int cnt = 0;
		
		if (ox == 0 && oy == 0){
			check(cnt,s,t,pos,r);
		}
		if (ox == 0 && oy == 1){
			for (auto v:vt) check(cnt,s,v,pos,r);
		}
		if (ox == 1 && oy == 0){
			for (auto u:vt) check(cnt,u,t,pos,r);
		}
		if (ox == 1 && oy == 1){
			for (auto u:vt) for (auto v:vt){
				check(cnt,u,v,pos,r);
			}	
		}
		cout << cnt << "\n";
	}
}
void baoli(){
	cin >> m;
	F(i,1,m){
		int s,t,ox,oy,r;
		cin >> s >> t >> ox >> oy >> r;
		dfs(s,0);
		int cnt = 1;
		F(i,1,n) if (siz[i] > siz[t]) ++cnt;
		cout << (cnt == r) << "\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin >> testid;
	cin >> n;
	F(i,1,n-1){
		int u,v; cin >> u >> v;
		go[u].pb(v), go[v].pb(u);
	}
	if (testid == 1) solveA();
	else baoli();
	return 0;
}
/*

*/ 
