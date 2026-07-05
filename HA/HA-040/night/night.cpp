#include <iostream>
#include <deque>
#include <vector>

using namespace std;

const int maxn = 20;

int testId;

int n, m;
int a[maxn], b[maxn];
int ans = false;
vector<int> ansop;

void dfs(deque<int> ca, vector<int> ops) {
	if(ca.size() == m) {
		bool flag = true;
		int i = 1;
		for(auto v : ca) {
			if(v != b[i]) {
				flag = false;
				break;
			}
			i++;
		}
		
		if(flag == true) {
			ansop = ops;
			ans = true;
		}
		return;
	}
	
	deque<int> cop(ca);
	vector<int> cops(ops);
	
	int f1 = cop.front();
	cop.pop_front();
	int f2 = cop.front();
	cop.pop_front();
	cop.push_back(f1 ^ f2);
	cops.emplace_back(1);
	dfs(cop, cops);
	
	int b1 = ca.back();
	ca.pop_back();
	int b2 = ca.back();
	ca.pop_back();
	ca.push_front(b1 ^ b2);
	ops.emplace_back(2);
	dfs(ca, ops);
}

void solve() {
	cin >> n >> m;

	if(testId <= 2) {
		deque<int> q;
		
		for(int i = 1; i <= n; i++) {
			cin >> a[i];
			q.push_back(a[i]);
		}
		for(int i = 1; i <= m; i++) {
			cin >> b[i];
		}
		
		ans = false;
		dfs(q, vector<int>());
		
		if(ans) {
			cout << "Yes" << '\n';
			for(auto v : ansop) {
				cout << v << " ";
			}
			cout << '\n';
		} else {
			cout << "No" << '\n';
		}
	} else if(testId == 3) {
		int xr = 0;
		for(int i = 1; i <= n; i++) {
			int a;
			cin >> a;
			
			xr ^= a;
		}
		
		int m0;
		cin >> m0;
		if(m0 == xr) {
			cout << "Yes" << '\n';
			for(int i = 1; i < n; i++) {
				cout << 1 << " ";
			}
			cout << '\n';
		} else {
			cout << "No" << '\n';
		}
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	int t;
	cin >> testId >> t;
	
	while(t--) {
		solve();
	}
}
