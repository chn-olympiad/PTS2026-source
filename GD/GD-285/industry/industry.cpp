#include<iostream>
#include<cstdio>
#include<vector>
#include<algorithm>

using namespace std;

const int N = 1e5 + 10;
int c, n, m, u, v, s, t, ox, oy, r, x;
vector<int> g[N];

struct Node{
	vector<Node> vec;
	
	void upd(){
		for(Node i: vec) i.upd();
		sort(vec.begin(), vec.end(), greater<Node>());
	}
	
	bool operator > (const Node & o) const{
		for(int i = 0; i < (int)min(vec.size(), o.vec.size()); i++){
			if(vec[i] > o.vec[i]) return 1;
			if(vec[i] < o.vec[i]) return 0;
		}
		return vec.size() > o.vec.size();
	}
	
	bool operator < (const Node & o) const{
		for(int i = 0; i < (int)min(vec.size(), o.vec.size()); i++){
			if(vec[i] < o.vec[i]) return 1;
			if(vec[i] > o.vec[i]) return 0;
		}
		return vec.size() < o.vec.size();
	}
	
	void output(){
		if(vec.empty()) cout << 'o';
		else{
			cout << '{';
			for(int i = 0; i < (int)vec.size(); i++){
				vec[i].output();
				if(i < (int)vec.size()-1) cout << ',';
			}
			cout << '}';
		}
	}
} a[N];

void add_node(int u, int f, int rt){
	for(int v: g[u]){
		if(v == f) continue;
		a[rt].vec.push_back(a[v]);
		add_node(v, u, rt);
	}
}

void dfs(int u, int f){
	for(int v: g[u]){
		if(v == f) continue;
		dfs(v, u);
	}
	add_node(u, f, u);
	a[u].upd();
}

int f(int x, int y){
	for(int i = 1; i <= n; i++) a[i].vec.clear();
	dfs(x, 0); int res = 1;
//	cout << "root:" << x << '\n';
//	for(int i = 1; i <= n; i++){
//		a[i].output();
//		cout << '\n';
//	}
	for(int i = 1; i <= n; i++){
		if(a[i] > a[y]) res++;
	}
	return res;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for(int i = 1; i < n; i++){
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for(int i = 1; i <= n; i++){
		if((int)g[i].size() == n-1) x = i;
	}
//	for(int i = 1; i <= n; i++){
//		for(int j = 1; j <= n; j++){
//			cout << i << ' ' << j << ' ' << f(i, j) << '\n';
//		}
//	}
	cin >> m;
	while(m--){
		cin >> s >> t >> ox >> oy >> r;
//		if(c == 1){
//			int bgrtnum = 0, bglfnum = 0, edrtnum = 0, edlfnum = 0, ans = 0;
//			if(ox){
//				if(s == x && t == x) bgrtnum = 1;
//				else if(s == x) bgrtnum = bglfnum = 1;
//				else if(t == x) bgrtnum = bglfnum = 1;
//				else if(s == t) bglfnum = 1;
//				else bgrtnum = 1, bglfnum = 2;
//			}
//			else{
//				if(s == x) bgrtnum = 1;
//				else bglfnum = 1;
//			}
//			if(oy){
//				if(s == x && t == x) edrtnum = 1;
//				else if(s == x) edrtnum = edlfnum = 1;
//				else if(t == x) edrtnum = edlfnum = 1;
//				else if(s == t) edlfnum = 1;
//				else edrtnum = 1, edlfnum = 2;
//			}
//			else{
//				if(t == x) edrtnum = 1;
//				else edlfnum = 1;
//			}
//			ans += bgrtnum*edrtnum*(1 <= r);
//			ans += bgrtnum*edlfnum*(2 <= r);
//			ans += bglfnum*edrtnum*(2 <= r);
//			ans += bglfnum*edlfnum*(3 <= r);
//			if(ox && oy){
//				ans -= bglfnum*(3 <= r);
//				ans += bglfnum*(1 <= r);
//			}
//			else if(oy){
//				ans -= (2 <= r);
//				ans += (1 <= r);
//			}
//			cout << ans << '\n';
//				if(s == x){
//					if(t == x) cout << (1 <= r) << '\n';
//					else cout << (2 <= r) << '\n';
//				}
//				else{
//					if(s == t) cout << (1 <= r) << '\n';
//					else if(t == x) cout << (2 <= r) << '\n';
//					else cout << (3 <= r) << '\n''
//				}
//		}
//		else{
			cout << (f(s, t) <= r) << '\n';
//		}
	}
	return 0;
} 
