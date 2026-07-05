#include <bits/stdc++.h>

using namespace std;

int c, T;
int n, m;
int a[200010], b[200010];
int opt[200010];
mt19937 rng(time(0));

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	cin >> c >> T;
	while (T--) {
		cin >> n >> m;
//		cout << n << ' ' << ' ' << m << endl;
		for (int i = 1; i <= n; ++i) cin >> a[i];
		for (int i = 1; i <= m; ++i) cin >> b[i];
		
//		cout << n << "dfufufufufufu" << ' ' << (n <= 20) << endl;
		if (m == 1) {
			int t = 0;
			for (int i = 1; i <= n; ++i) t ^= a[i];
			if (t != b[1]) cout << "No\n";
			else {
				cout << "Yes\n";
				for (int i = 1; i < n; ++i) cout << 1 << ' ';
				cout << "\n";
			} 
			
			continue;
		}

		if (n <= 20) {
			int t = n - m;

			bool is_ = false;
			
			if (t) {
				for (int i = 0; i <= (1 << t); ++i) {
					deque<int> se;
					
					for (int j = 1; j <= n; ++j) se.push_back(a[j]);
//					cerr << i << endl;
					for (int j = 1; j <= n - m; ++j) {
						if ((i >> (j - 1)) & 1) {
							int v1 = se.back(); se.pop_back();
							int v2 = se.back(); se.pop_back();
							
							se.push_front(v1 ^ v2);
							opt[j] = 2;
						} else {
							int v1 = se.front(); se.pop_front();
							int v2 = se.front(); se.pop_front();
							
							se.push_back(v1 ^ v2);
							opt[j] = 1;
						}
					}

					bool ist = true;
					for (int j = 0; j < m; ++j) if (se[j] != b[j + 1]) ist = false;
					
					is_ |= ist;
					if (ist) {
						break;
					}
				}
				
				if (is_) {
					cout << "Yes\n";
					
//					if (true) {
//						for (int i = 1; i <= n; ++i) cout << a[i] << ' ';
//						cout << endl;
//						for (int i = 1; i <= m; ++i) cout << b[i] << ' ';
//						cout << endl;
//						deque<vector<int>> t;
//						for (int i = 1; i <= n; ++i) t.push_back({i});
//						for (int j = 1; j <= n - m; ++j) {
//							if (opt[j] == 1) {
//								auto p1 = t.front(); t.pop_front();
//								auto p2 = t.front(); t.pop_front();
//								
//								t.push_back({});
//								for (auto v : p1) t.back().push_back(v);
//								for (auto v : p2) t.back().push_back(v);
//							} else {
//								auto p1 = t.back(); t.pop_back();
//								auto p2 = t.back(); t.pop_back();
//								
//								t.push_front({});
//								for (auto v : p1) t.front().push_back(v);
//								for (auto v : p2) t.front().push_back(v); 
//							}
//						}
//						
//						for (auto v : t) {
//							cout << "____" << ' ' << v.size() << endl;
//							for (auto p : v) cout << p << ' ';
//							cout << endl;
//						}
//					}

					for (int j = 1; j <= n - m; ++j) {
						cout << opt[j] << ' ';
					}
					cout << "\n";
				} else {
					cout << "No\n";
				}
				
				continue;
			}else {
				bool is_ = false;
				for (int i = 1; i <= n; ++i) {
					if (a[i] != b[i]) is_ = true;
				}
				
				if (is_) cout << "No\n";
				else cout << "Yes\n\n";
				
				continue;
			}

			continue;
		}
		
//		if (c >= 9 && c <= 11) {
//			
//		}

		if (n <= 250) {
			int t = n - m;

			bool is_ = false;
			
			if (t) {
				bool is_ = true;
				for (int i = 1; i <= n; ++i) {
					bool ok = false;

					for (int j = 1; j <= n; ++j) {
						int t = 0;
						for (int k = j; k <= n; ++k) {
							t ^= a[k];
							
							if (t == b[i]) ok = true;
						}
					}
					
					int p = 0;
					for (int j = 1; j <= n; ++j) {
						p ^= a[j];

						int t = 0;						
						for (int k = n; k > j; --k) {
							t ^= a[k];
							
							if (t ^ p == b[i]) ok = true;
						}
					}
					
					is_ &= ok;
				}
				
				if (!is_) {
					cout << "No\n";
					continue;
				} 
				is_ = false;
				
				for (int i = 1; i <= 60000; ++i) {
					deque<int> se;
					
					for (int j = 1; j <= n; ++j) se.push_back(a[j]);
//					cerr << i << endl;
					for (int j = 1; j <= n - m; ++j) {
						if (rng() & 1) {
							int v1 = se.back(); se.pop_back();
							int v2 = se.back(); se.pop_back();
							
							se.push_front(v1 ^ v2);
							opt[j] = 2;
						} else {
							int v1 = se.front(); se.pop_front();
							int v2 = se.front(); se.pop_front();
							
							se.push_back(v1 ^ v2);
							opt[j] = 1;
						}
					}

					bool ist = true;
					for (int j = 0; j < m; ++j) if (se[j] != b[j + 1]) ist = false;
					
					is_ |= ist;
					if (ist) {
						break;
					}
				}
				
				if (is_) {
					cout << "Yes\n";

					for (int j = 1; j <= n - m; ++j) {
						cout << opt[j] << ' ';
					}
					cout << "\n";
				} else {
					cout << "No\n";
				}
				
				continue;
			}else {
				bool is_ = false;
				for (int i = 1; i <= n; ++i) {
					if (a[i] != b[i]) is_ = true;
				}
				
				if (is_) cout << "No\n";
				else cout << "Yes\n\n";
				
				continue;
			}
		}
	}

	return 0;
}
