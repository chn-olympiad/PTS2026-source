#include <bits/stdc++.h>

using namespace std;

int c, T; 
int n, k;
string s;
int f[2010][2];
int id[2010];
pair<int, int> g[2010][2];

int get(const string& t) {
	int sz = t.size();
	int ans = 0;
	for (int i = 0; i < sz; ++i) {
		
		bool is_ = true;
		for (int j = i; j < sz; ++j) {
			if (is_ && j - i + 1 > n) break;
			if (!is_) {
				++ans;
				continue;
			}

			if (t[j] != s[j - i]) {
				is_ = false;
				if (t[j] < s[j - i]) ++ans;
				else break;
			} else {
				if (j - i + 1 != n)
					++ans;
				is_ = true;
			}
		}
	}
	
	return ans;
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	cin >> c >> T;
	while (T--) {
		cin >> n >> k;
		cin >> s;
		
		if (c >= 0 && c <= 3) {
			bool is_ = true;
			for (int i = n; i <= 15; ++i) {
				if (i == n) {
					if (get(s) == k) {
						cout << s << "\n"; 
						is_ = false;
						break; 
					}
				} else {
					for (int j = 0; j < (1 << i); ++j) {
						string t;
						for (int k = 0; k < i; ++k) t += ((j >> k) & 1) + '0';
						if (t.find(s) == t.npos) continue;
						
						if (get(t) == k) {
							cout << t << "\n"; 
							is_ = false;
							break;
						}
					}
				}
				
				if (!is_) break;
			}
			
			if (is_) cout << "Impossible\n";
			continue;
		}
		
		if (c >= 4 && c <= 6) {
			for (int i = 0; i <= k; ++i) {
				for (int j = 0; j <= k; ++j)
					f[i][j] = (1 << 30);
			}
			
			f[0][0] = 0;
			for (int i = 1; i <= k; ++i) {
				int val = 0;
				for (int j = 1; j < n && j <= i; ++j) val += i - j + 1;
				if (val > k) break;
				id[val] = i;

				for (int j = val; j <= k; ++j) {
					if (i < n) {
						if (f[j - val][0] != (1 << 30) && f[j - val][0] + i + 1 < f[j][0]) {
							f[j][0] = f[j - val][0] + i + 1;
							g[j][0] = {j - val, 0};
						}
					} else {
						if (f[j - val][0] != (1 << 30) && f[j - val][0] + i + 1 < f[j][1]) {
							f[j][1] = f[j - val][0] + i + 1;
							g[j][1] = {j - val, 0};
						}
						
						if (f[j - val][1] != (1 << 30) && f[j - val][1] + i + 1 < f[j][1]) {
							f[j][1] = f[j - val][0] + i + 1;
							g[j][1] = {j - val, 1};
						}
					}
				}
			}
			
			if (f[k][1] == (1 << 30)) cout << "Impossible\n";
			else {
				pair<int, int> t = {k, 1};
				while (t.first) {
					auto p = g[t.first][t.second];
					
					int cnt = id[t.first - p.first];
					
					for (int i = 1; i <= cnt; ++i) cout << 0;
					if (p.first) cout << 1;
					t = p;
				}
				
				cout << "\n";
			}
			
			continue;
		}
	}

	return 0;
}
