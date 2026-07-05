#include <bits/stdc++.h>
using namespace std;
#define int long long
int C, t, n, m, a[500], b[500];
bool f;
vector<int>ans;
void dfs(int l, int r){
	if (f){
		return;
	}
	cout << l << "-" << r << endl;
	for (int i = l; i <= r; i++){
		cout << a[i] << " ";
	}
	cout << endl;
	if (r - l + 1 == m){
		bool flag = 1;
		for (int i = l; i <= r; i++){
			if (a[i] != b[i - l + 31]){
				flag = 0;
			}
		}
		if (flag){
			f = 1;
			cout << "Yes" << endl;
			for (int i = 0; i < ans.size(); i++){
				cout << ans[i] << " ";
			}
			cout << endl;
		}
		return;
	}
	int x = a[l], y = a[l + 1];
	a[r + 1] = a[l] ^ a[l + 1];
	a[l] = 0;
	a[l + 1] = 0;
	ans.push_back(1);
	dfs(l + 2, r + 1);
	ans.pop_back();
	a[l] = x;
	a[l + 1] = y;
	a[r + 1] = 0;
	x = a[r];
	y = a[r - 1];
	a[l - 1] = a[r] ^ a[r - 1];
	a[r] = 0;
	a[r - 1] = 0;
	ans.push_back(2);
	dfs(l - 1, r - 2);
	ans.pop_back();
	a[r] = x;
	a[r - 1] = y;
	a[l - 1] = 0;
}
signed main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> C >> t;
	while (t--){
		f = 0;
		cin >> n >> m;
		for (int i = 1; i <= n; i++){
			cin >> a[i + 30];
		}
		for (int i = 1; i <= m; i++){
			cin >> b[i + 30];
		}
		dfs(31, n + 30);
		if (!f){
			cout << "No" << endl;
		}
	}
	return 0;
}

