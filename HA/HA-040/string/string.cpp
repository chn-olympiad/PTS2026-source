#include <iostream>

using namespace std;

// hai you qing ye mo ka.

int testId;

int f[51];
string constr[51];
int ts[9] = {1, 3, 6, 10, 15, 21, 28, 36, 45};

void solve1(int v, int n) {
	for(int i = 0; i <= v; i++) {
		f[i] = v + 1;
	}
	f[0] = 0;
	constr[0] = string();
	for(int i = 1; i <= v; i++) {
		int minj = 0;
		for(int j = 0; j < min(9, n - 1); j++) {
			if(ts[j] > i) continue;
			//f[i] = min(f[i], f[i - ts[j]] + j + 2);
			if(f[i - ts[j]] + j + 2 < f[i]) {
				minj = j;
				f[i] = f[i - ts[j]] + j + 2;
			}
		}
		for(auto c : constr[i - ts[minj]]) {
			constr[i].push_back(c);
		}
		for(int j = 1; j <= minj + 1; j++) {
			constr[i].push_back('0');
		}
		constr[i].push_back('1');
	}
	for(int i = 1; i <= v; i++) {
		constr[i].pop_back();
	}
}

string bruteforce(string os, int k) {
	for(int len = os.size(); len <= 15; len++) {
		int s = 1 << len;
		for(int S = 0; S < s; S++) {
			string b;
			for(int j = 0; j < len; j++) {
				if((S >> j) & 1) {
					b.push_back('1');
				} else {
					b.push_back('0');
				}
			}
			
			bool issubstr = false;
			
			for(int i0 = 0; i0 + os.size() - 1 < len; i0++) {
				bool flag = true;
				
				for(int i = i0; i - i0 + 1 <= os.size(); i++) {
					if(os[i - i0] != b[i]) {
						flag = false;
					}
				}
				
				if(flag) {
					issubstr = true;
				}
			}
			
			if(!issubstr) {
				continue;
			}

			int res = 0;

			for(int l = 0; l < len; l++) {
				bool less = false;
				for(int r = l; r < len; r++) {
					int pi = r - l;
//					if(l == 1 && r == 1 && b == "11010") cout << b[r] << "  " << os[pi] << endl;
//					if(l == 1 && r == 2 && b == "11010") cout << b[r] << "---" << os[pi] << " " << less << endl;
					if(r - l + 1 > os.size()) {
						if(less) {
							res++;
						}
						continue;
					}
					else if(r - l + 1 == os.size()) {
						if(b[r] < os[pi] || less) {
//							if(b == "0101") cout << l << " " << r << endl;
							res++;
						} else {
							break;
						}
					} else {
						if(less) {
							res++;
//							if(b == "0101") cout << l << " " << r << endl;
						} else if(b[r] < os[pi]) {
							less = true;
//							if(b == "0101") cout << l << " " << r << endl;
							res++;
						} else if (b[r] == os[pi]) {
//							if(b == "0101") cout << l << " " << r << endl;
							res++;
						} else {
							break;
						}
					}
				}
			}
			
			if(res == k) {
				return b;
			}
		}
	}
	
	return string("-");
}

void solve() {
	int n, k;
	cin >> n >> k;

	solve1(50, n - 1);

	string s;
	cin >> s;

	if(testId <= 3) {
		string ans = bruteforce(s, k);
		
		if(ans[0] == '-') {
			cout << "Impossible" << '\n';
		} else {
			cout << ans << '\n';
		}
	} else if(testId <= 6) {
		if(n * (n - 1) / 2 + (n - 1) > k) {
			cout << "Impossible" << '\n';
			return;
		}
		int b1 = n * (n - 1) / 2 + (n - 1);
		k -= b1;
		int minb2 = 0, fmin = 100000000;
		int fl = false;

		for(int b2 = (k - 50) / (n - 1); b2 <= k / (n - 1); b2++) {
			if(b2 < 0) continue;
			int sk = k - b2 * (n - 1);
//			cout << sk << endl;
			if(sk > 50) continue;
			if(sk < 0) continue;
			if(sk == 0) {
				if(b2 + 1 < fmin) {
					fmin = b2 + 1;
					minb2 = b2;
					fl = true;
				}
			} else if(constr[sk].size() + b2 + 1 < fmin) {
				fmin = constr[sk].size() + b2 + 1;
				minb2 = b2;
			}
		}

		int s1 = n + minb2;

		for(int i = 1; i <= s1; i++) {
			cout << "0";
		}

		if(!fl) {
			cout << "1" << constr[k - minb2 * (n - 1)] << '\n';
		} else {
			cout << '\n';
		}
	} else if(testId <= 9) {
		int b1 = n * (n - 1) / 2 + (n - 1);
		if(b1 > k) {
			cout << "Impossible" << '\n';
			return;
		}
		
		k -= b1;
		
		
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	int t;
	cin >> testId >> t;

	while(t--) {
		solve();
	}

	return 0;
}
