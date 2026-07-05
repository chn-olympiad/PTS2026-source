#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 5e3 + 5;

int n, m;
int a[N], b[N];
int flag, res[N], tmp[N];

deque<int> q; 
void dfs(int u){
	if (u == n - m + 1){
		int t = 1, cnt = 0;
		for (auto i : q){
			t &= (i == b[++cnt]);
		}
		if (t == 1){
			flag = 1;
			for (int i = 1; i <= n - m; i++) res[i] = tmp[i];
		}
		return ;
	}
	
	int x, y;
	x = q.back(), q.pop_back();
	y = q.back(), q.pop_back();
	q.push_front(x ^ y);
	tmp[u] = 2, dfs(u + 1);
	q.pop_front();
	q.push_back(y), q.push_back(x);
	
	x = q.front(), q.pop_front();
	y = q.front(), q.pop_front();
	q.push_back(x ^ y);
	tmp[u] = 1, dfs(u + 1);
	q.pop_back();
	q.push_front(y), q.push_front(x);
}

int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int id, T; cin >> id >> T;
	if (id == 3){
		while (T--){
			cin >> n >> m;
			int sum = 0;
			for (int i = 1; i <= n; i++) cin >> a[i], sum ^= a[i];
			for (int i = 1; i <= n; i++) cin >> b[i];
			if (sum == b[1]){
				cout << "Yes" << '\n';
				cout << "1 1" << '\n';
			}
			else cout << "No" << '\n';
		}
		return 0;
	} 
	
	while (T--){
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= m; i++) cin >> b[i];
		
		flag = 0;
		while (q.size()) q.pop_back();
		for (int i = 1; i <= n; i++) q.push_back(a[i]);
		dfs(1);
		
		if (flag){
			cout << "Yes" << '\n';
			for (int i = 1; i <= n - m; i++) cout << res[i] << ' ';
			cout << endl;
		}
		else cout << "No" << endl; 
	}
	
	return 0;
}
