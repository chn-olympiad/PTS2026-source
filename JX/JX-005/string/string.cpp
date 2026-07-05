#include<bits/stdc++.h>
using namespace std;
#define int long long

void brute_force() {
	int n, k; cin >> n >> k;
	string s; cin >> s;
	for(int len = 1; len <= 15; len++)
		for(int i = 0; i < (1 << len); i++) {
			string t; 
			for(int j = 0; j < len; j++)
				if(i & (1 << j)) t += '1';
				else t += '0';
			if(t.find(s) == -1) continue;
			int temp = 0;
			for(int l = 0; l < len; l++)
				for(int r = l; r < len; r++)
					if(t.substr(l, r - l + 1) < s) temp++;
			if(temp == k) { cout << t << '\n'; return; } 
		}
	cout << "Impossible\n";
}
void task_A() {
	int n, k; cin >> n >> k;
	string s; cin >> s;
	if(n * (n - 1) / 2 + (n - 1) > k) { cout << "Impossible\n"; return; }
	if(n == 1) { cout << "Impossible\n"; return; }
	vector<int> p(2001);
	for(int i = 1; i <= 2000; i++)
		p[i] = p[i - 1] + min(i, n - 1);
	vector<int> f(2001, 0x3f3f3f3f), pre(2001); f[0] = 0;
	for(int i = 1; i <= 2000; i++)
		for(int j = 1; j <= 2000; j++)
			if(p[j] <= i) {
				f[i] = min(f[i], f[i - p[j]] + j + 1);
				if(f[i] == f[i - p[j]] + j + 1) pre[i] = j;
			}
	string t; int now = k;
	while(now) {
		for(int j = 1; j <= pre[now]; j++)
			t += '0';
		now = now - p[pre[now]]; if(now) t += '1';
	} cout << t << '\n';
}

signed main() {
	ios::sync_with_stdio(false);
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int id, t = 1;
	cin >> id >> t;
	while(t--) {
		if(id <= 3) brute_force();
		else if(id <= 6) task_A();
	}
	return 0;
}