#include <bits/stdc++.h>
using namespace std;

#define For(i, a, b) for (auto i = (a); i <= (b); i++)
#define Rof(i, a, b) for (auto i = (a); i >= (b); i--)
#define sr cin
#define sw cout
#define endl '\n'
using i64 = long long;

int n, m;
deque<int> a, b;
vector<int> tmp;
bool g;

void dfs(int p) {
	if (p == n - m) {
		if (a == b) {
			g = true;
			sw << "Yes" << endl;
			for (int i : tmp) {
				sw << i << " ";
			}
			sw << endl;
		}
		return;
	}
	int x = a.front();
	a.pop_front();
	int y = a.front();
	a.pop_front();
	a.push_back(x ^ y);
	tmp.push_back(1);
	dfs(p + 1);
	tmp.pop_back();
	if (g) return;
	a.pop_back();
	a.push_front(y);
	a.push_front(x);
	x = a.back();
	a.pop_back();
	y = a.back();
	a.pop_back();
	a.push_front(x ^ y);
	tmp.push_back(2);
	dfs(p + 1);
	tmp.pop_back();
	if (g) return;
	a.pop_front();
	a.push_back(y);
	a.push_back(x);
}

void mika() {
	sr >> n >> m;
	g = false;
	a.clear(), b.clear();
	For(i, 1, n) {
		int x;
		sr >> x;
		a.push_back(x);
	}
	For(i, 1, m) {
		int x;
		sr >> x;
		b.push_back(x);
	}
	dfs(0);
	if (!g) {
		sw << "No" << endl;
	}
}

int main(int argc, char const* argv[]) {
	ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, T;
	sr >> c >> T;
	while (T--) mika();
	return 0;
}