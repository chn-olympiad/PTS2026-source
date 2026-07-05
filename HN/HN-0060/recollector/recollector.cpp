#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>

using namespace std;
using pii = pair<int, int>;

ifstream fin("recollector.in");
ofstream fout("recollector.out");

const int kN = 5e3 + 1, kV = 1e5 + 1, kM = 998244353;

unordered_map<int, int> c[kN], b[kN], _b[kN], mp[kN], pre[kN], nxt[kN];
int T, C, n, ans, inv[kV], f[kN][kN];
vector<int> e[kN];

int Pow(int x, int y) {
	int res = 1;
	for (; y; y >>= 1, x = 1ll * x * x % kM)
		(y & 1) && (res = 1ll * res * x % kM);
	return res;
}
void Dfs(int x, int fa) {
	for (int i = 0; i < e[x].size(); i++)
		if (e[x][i] == fa)
			swap(e[x][i], e[x][e[x].size() - 1]);
	if (x != 1)
		e[x].pop_back();
	for (int i : e[x])
		Dfs(i, x);
	int r = e[x].size() - 1;
	if (e[x].empty()) {
		mp[x][1] = 1;
		return;
	}
	for (int i = 0; i <= r; i++)
		c[i].clear(), pre[i].clear(), nxt[i].clear();
	pre[0] = mp[e[x].front()], nxt[r] = mp[e[x].back()];
	for (int _ = 1; _ <= r; _++) {
		int i = e[x][_];
		for (auto it : mp[i])
			for (auto _it : pre[_ - 1])
				pre[_][it.first + _it.first] = (pre[_][it.first + _it.first] + 1ll * it.second * _it.second % kM) % kM;
	}
	for (int _ = r - 1; _ >= 0; _--) {
		int i = e[x][_];
		for (auto it : mp[i])
			for (auto _it : nxt[_ + 1])
				nxt[_][it.first + _it.first] = (nxt[_][it.first + _it.first] + 1ll * it.second * _it.second % kM) % kM;
		if (_ < r)
			for (auto it : pre[_ - 1])
				for (auto _it : nxt[_ + 1])
					c[_][it.first + _it.first] = (c[_][it.first + _it.first] + 1ll * it.second * _it.second % kM) % kM;
	}
	if (r >= 1)
		c[r] = pre[r - 1], c[0] = nxt[1];
	else
		c[0][0] = 1;
	for (int _ = 0; _ <= r; _++) {
		int i = e[x][_], t, _t;
		for (auto it : c[_]) {
			for (auto _it : mp[i]) {
				t = 1ll * it.second * _it.second % kM * it.first % kM * inv[it.first + _it.first] % kM; // 不选
				_t = 1ll * it.second * _it.second % kM * _it.first % kM * inv[it.first + _it.first] % kM; // 选择
				b[x][i] = (b[x][i] + t) % kM, _b[x][i] = (_b[x][i] + _t) % kM;
				mp[x][_it.first + 1] = (1ll * mp[x][_it.first + 1] + _t % kM) % kM;
			}
		}
	}
}
void Calc(int x, int t) {
	for (int i : e[x]) 
		for (int j = 0; j <= t; j++) 
			f[i][j] = (1ll * f[i][j] + 1ll * f[x][j] * _b[x][i] % kM) % kM, f[i][j + 1] = 1ll * f[x][j] * b[x][i] % kM;
	for (int i = 0; i <= t; i++)
		ans = (ans + 1ll * i * f[x][i] % kM) % kM;
	for (int i : e[x])
		Calc(i, t + 1);
}

int main() {
	fin.tie(0)->sync_with_stdio(0);
	inv[0] = 1;
	for (int i = 1; i < kN; i++)
		inv[i] = Pow(i, kM - 2);
	fin >> C >> T;
	while (T--) {
		fin >> n;
		for (int i = 1, x, y; i < n; i++)
			fin >> x >> y, e[x].push_back(y), e[y].push_back(x);
		f[1][0] = 1, Dfs(1, -1), Calc(1, 0);
		fout << ans << '\n';
		for (int i = 1; i <= n; i++) {
			e[i].clear(), mp[i].clear(), b[i].clear(), _b[i].clear(), ans = 0;
			for (int j = 0; j <= n; j++)
				f[i][j] = 0;
		}
	}
	return 0;
}