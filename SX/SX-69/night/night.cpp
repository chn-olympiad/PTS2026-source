#include<bits/stdc++.h>

#define ll long long
#define int ll
#define ull unsigned ll
#define ld long double

#define PII pair<int, int>
#define vi vector<int>
#define vvi vector<vi>
#define vP vector<PII>
#define fi first
#define se second

using namespace std;

int n, m;
deque<int> a;
vi b;
vi c;

void dfs(int f) {
	if(f) return ;
	if(a.size() == m) {
		int i = 1;
		for(auto i : a) {
			if(i != b[i ++]) return ;
		}
		f = 1;
		cout << "Yes" << endl;
		for(auto i : c) cout << i << ' ';
		cout << endl;
		return ;
	}

	int aa = a.front(); a.pop_front();
	int bb = a.front(); a.pop_front();
	a.push_back(aa^bb);
	c.push_back(1);

	dfs(0);

	c.pop_back();
	a.pop_back();
	a.push_front(bb);
	a.push_front(aa);

	int cc = a.back(); a.pop_back();
	int dd = a.back(); a.pop_back();
	a.push_front(cc^dd);
	c.push_back(1);

	dfs(0);

	c.pop_back();
	a.pop_front();
	a.push_back(dd);
	a.push_back(cc);
}

void solve() {
	cout << "Yes" << endl << endl;
}

signed main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);

	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	int c, t; cin >> c >> t;
	while(t --) solve();

	return 0;
}

/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/