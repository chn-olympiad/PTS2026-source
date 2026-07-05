#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdio>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
#define FINENAME "industry"
const int N = 2e3 + 10;
int n, q, rnk[N][N];
vector <int> G[N];
vector <string> bas[N]; 
string s[N];
int idx[N];

bool strless(string u, string v) {
	for(int i = 0; i < min(u.length(), v.length()); i++) {
		if(u[i] == v[i]) continue;
		return u[i] < v[i];
	}
	return u.length() < v.length();
}

bool basbigger(int u, int v) {
	for(int i = 0; i < min(bas[u].size(), bas[v].size()); i++) {
		if(bas[u][i] == bas[v][i]) continue;
		return bas[u][i] > bas[v][i];
	}
	return bas[u].size() > bas[v].size();
}

bool cmp(int u, int v) {
    return basbigger(u, v);
}

void dfs(int u, int f) {
    string tmp = "";
    int cntson = G[u].size() - 1;
    for(auto v : G[u]) {
        if(v == f) continue;
        dfs(v, u);
        for(auto i : bas[v]) bas[u].push_back(i);
    }
    if(bas[u].empty()) bas[u].push_back("O"), s[u] = bas[u][0];
    else {
        s[u] = "{";
        sort(bas[u].begin(), bas[u].end(), strless);
        for(auto i : bas[u]) {
            cntson--;
            s[u] = s[u] + i + ",";
        }
        if(*s[u].rbegin() == ',') s[u].pop_back();
        s[u] = s[u] + "}";
        bas[u].push_back(s[u]);
    }
    return void();
}

void solve() {
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        G[u].push_back(v); G[v].push_back(u);
    } 
    for(int rt = 1; rt <= n; rt++) {
        for(int i = 1; i <= n; i++) s[i] = "", bas[i].clear();
        dfs(rt, rt);
        //for(int i = 1; i <= n; i++) cout << "a " << rt << "," << i << " = " << s[i] << '\n';
        for(int i = 1; i <= n; i++) idx[i] = i;
        sort(idx + 1, idx + n + 1, cmp);
		//for(int i = 1; i <= n; i++) cout << idx[i] << ' '; cout << '\n';
        for(int i = 1; i <= n; i++) rnk[rt][idx[i]] = i; 
    }
	cin >> q;
    while(q--) {
        int u, v, o1, o2, r;
        cin >> u >> v >> o1 >> o2 >> r;
        cout << (rnk[u][v] <= r ? "1\n" : "0\n"); 
    }
//	for(int i = 1; i <= n; i++) {
//		for(int j = 1; j <= n; j++) {
//			cout << "rnk " << i << ", " << j << " = " << rnk[i][j] << '\n';
//		}
//	}
    return void();
}

int main() {
    #ifdef FILENAME
    freopen(FILENAME ".in", "r", stdin);
    freopen(FILENAME ".out", "w", stdout);
    #endif
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int c, T = 1; cin >> c;
    while(T--) solve();
    return 0;
}