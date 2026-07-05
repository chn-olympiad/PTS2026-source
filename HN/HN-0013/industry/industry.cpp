#include <bits/stdc++.h>
using namespace std;
struct node {
	int x, v;
	bool operator == (const node &b) const {
		return x == b.x && v == b.v;
	}
	bool operator < (const node &b) const {
		return x ^ b.x ? x > b.x : v > b.v;
	}
};
vector<int> v[100005];
vector<node> b[100005];
int c, n, m, r, rt, cnt, ans, p[100005], id[100005], dfn[100005], siz[100005];
bool cmp(vector<node> a, vector<node> b) {
	for(int i = 0; i < a.size(); i++) {
		if(i > b.size())
			return 1;
		if(a[i] == b[i])
			continue;
		return a[i] < b[i];
	}
	return 0;
}
void dfs(int x, int fa) {
	siz[id[dfn[x] = ++cnt] = x] = 1, b[x].clear();
	for(int i : v[x])
		if(i ^ fa) {
			dfs(i, x), siz[x] += siz[i];
			for(auto j : b[i])
				if(j.x != siz[i] - 1)
					b[x].push_back({j.x, j.v + 1});
				else
					b[x].push_back(j);
		}
	b[x].push_back({siz[x] - 1, 0}), sort(b[x].begin(), b[x].end());
	vector<node> tmp;
	for(auto i : b[x]) {
		tmp.push_back(i);
		while(tmp.size() > 1 && tmp.back().x == tmp[tmp.size() - 2].x && tmp.back().v == tmp[tmp.size() - 2].v) {
			node x = {tmp.back().x, tmp.back().v + 1};
			tmp.pop_back(), tmp.pop_back(), tmp.push_back(x);
		}
	}
	b[x] = tmp;
	return;
}
int f(int x, int y) {
	if(x == rt)
		if(r == 1)
			return (y == rt);
		else
			return 1;
	if(r == 1)
		return y == x;
	else if(r == 2)
		return (y == x || y == rt);
	return 1;
}
int f2(int x, int y) {
	if(x == y)
		return f(x, y);
	if(x == rt)
		return f(x, y) + f(x, x);
	int s = f(x, y) + f(x, x);
	if(y != rt)
		s += f(x, rt);
	return s;
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> n;
	for(int i = 1, x, y; i < n; i++)
		cin >> x >> y, v[x].push_back(y), v[y].push_back(x);
	cin >> m;
	if(c == 1) {
		for(int i = 1; i <= n; i++)
			if(v[i].size() == n - 1)
				rt = i;
		for(int x, y, o1, o2; m--;) {
			cin >> x >> y >> o1 >> o2 >> r;
			if(x == y || (!o1 && !o2))
				ans = f(x, y);
			else if(o1 && o2) {
				if(x != rt && y != rt)
					ans = f(x, y) + f(x, rt) + f(x, x) + f(rt, y) + f(rt, rt) + f(rt, x) + f(y, y) + f(y, rt) + f(y, x);
				else if(x != rt && y == rt)
					ans = f(x, y) + f(x, x) + f(rt, rt) + f(rt, x);
				else if(y != rt && x == rt)
					ans = f(x, y) + f(x, x) + f(y, y) + f(y, rt);
			}
			else if(o1) {
				if(x != rt && y != rt)
					ans = f(x, y) + f(rt, y) + f(y, y);
				else if(x != rt && y == rt)
					ans = f(x, y) + f(rt, y);
				else if(x == rt && y != rt)
					ans = f(x, y) + f(y, y);
			}
			else
				ans = f2(x, y);
			cout << ans << '\n';
		}
		return 0;
	}
	for(int x, y, o1, o2; m--;) {
		cin >> x >> y >> o1 >> o2 >> r, ans = cnt = 0;
		dfs(x, 0), iota(p + 1, p + n + 1, 1), sort(p + 1, p + n + 1, [&](int x, int y) {return cmp(b[x], b[y]);});
		if(b[y] == b[p[r]] || cmp(b[y], b[p[r]]))
			ans++;
		cout << ans << '\n';
	}
	return 0;
}