#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector < int >;
using pii = pair < int, int >;
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define qio() cin.tie(0) -> sync_with_stdio(0)
#define L(i, l, r) for (int i = l; i <= (int)r; i++)
#define R(i, r, l) for (int i = r; i >= (int)l; i--)
#define FileIO(filename) \
	freopen(filename ".in", "r", stdin); \
	freopen(filename ".out", "w", stdout)

vector < string > getsub(string str) {
	vector < string > ret;
	L(i, 0, sz(str) - 1) L(j, i, sz(str) - 1) {
		string tmp = "";
		L(p, i, j) tmp += str[p];
		ret.pb(tmp);
	}
	return ret;
}
bool cmin(int& x, int y) {
	return x > y ? x = y, 1 : 0;
}

int testid;
const int N = 203, K = 3003;

int n, k;
string s;

namespace all0 {
	int dp[K];
	void init() {
		memset(dp, 0x3f, sizeof dp);
		dp[0] = 0;
		L(i, 0, k) {
			L(j, 1, n - 1) {
				int cnt = j * (j + 1) / 2;
				if (i + cnt >= K) break;
				cmin(dp[i + cnt], dp[i] + j + 1);
			}
		}
	}
	void solve() {
		int itv = n * (n + 1) / 2 - 1;
		if (itv > k || n == 1) {
			cout << "Impossible\n";
			return;
		}
		k -= itv;
		all0::init();
		cout << s;
		int mn = dp[k], p = 0;
		L(i, 1, k / (n - 1)) {
			int rest = k - i * (n - 1);
			int val = i + dp[rest];
			if (val < mn) mn = val, p = i;
		}
		L(_, 1, p) cout << '0';
		k -= p * (n - 1);
		while (k) {
			L(j, 1, n - 1) {
				int cnt = j * (j + 1) / 2;
				if (cnt > k) break;
				if (dp[k] == dp[k - cnt] + j + 1) {
					cout << '1';
					L(_, 1, j) cout << '0';
					k -= cnt;
					break;
				}
			}
		}
		cout << '\n';
	}
}
namespace BF {
	void solve() {
		L(len, 1, 15) {
			L(i, 0, (1 << len) - 1) {
				string str = "";
				L(j, 0, len - 1) str += char('0' + (i >> j & 1));
				auto vec = getsub(str);
				int cnt = 0, flag = 0;
				for (auto t : vec) {
					flag |= t == s;
					cnt += t < s;
				}
				if (flag && cnt == k) {
					cout << str << '\n';
					return;
				}
			}
		}
		cout << "Impossible\n";
	}
}
namespace all1 {
	void solve() {
		auto vec = getsub(s);
		int itv = 0;
		for (auto t : vec) itv += t < s;
		if (itv > k) {
			cout << "Impossible\n";
			return;
		}
		L(len, n, 3000) {
			L(l, 1, len - n + 1) {
				int r = l + n - 1;
				int sum = (len - l + 1) * (len - l) / 2;
				sum += n - 1;
				sum += (l - 1) * (2 * len - l + 2) / 2;
				if (sum < k) continue;
				int lft = 0, rgt = l - 1, mid;
				auto calc = [&](int Mid) {
					int delta = (len - (n - 1) + 1) * Mid;
					delta -= Mid * (2 * l - Mid - 1) / 2;
					return delta;
				};
				while (lft <= rgt) {
					mid = (lft + rgt) >> 1;
					if (sum - calc(mid) > k) lft = mid + 1;
					else rgt = mid - 1;
				}
//				if (len == 16 && l == 4) cerr << lft << ' ' << rgt << "; " << sum << ' ' << k << " qwq\n";
//				if (len == 16 && l == 4) cerr << calc(1) << " ????\n";;
				int p = l - 1 - lft;
				sum -= calc(lft);
//				int p;
//				for (p = l - 1; p > 0 && sum > k; p--) sum -= len - p + 1 - (n - 1);
				if (sum == k) {
//					string ans = string(p, '0') + string(r - p, '1') + string(len - r, '0');
//					auto vec = getsub(ans);
//					int cnt = 0;
//					for (auto t : vec) cnt += t < s;
//					cerr << cnt << ' ' << k << " qwq\n";
					L(i, 1, p) cout << '0';
					L(i, p + 1, r) cout << '1';
					L(i, r + 1, len) cout << '0';
					cout << '\n';
					return;
				}
			}
		}
		cout << "Impossible\n";
	}
} // 还不对, 复杂度不对

void solve() {
	cin >> n >> k >> s;
	if (testid <= 3) {
		BF::solve();
		return;
	}
	if (testid <= 6 && testid >= 4) {
		all0::solve();
		return;
	}
	if (count(all(s), '0') == n) {
		all0::solve();
		return;
	}
	if (testid >= 7 && testid <= 9) {
		all1::solve();
		return;
	}
	auto vec = getsub(s);
	int itv = 0;
	for (auto t : vec) itv += t < s;
	if (itv > k) {
		cout << "Impossible\n";
		return;
	}
	int zeros = count(all(s), '0');
	L(len, n, 600) {
		L(l, len, len - n + 1) {
			int r = l + n - 1;
			int sum = (len - l + 1) * (len - l) / 2;
			sum += zeros * (zeros + 1) / 2;
			if (sum < k) continue;
			int p = l - 1;
			for (; p > 0 && sum > k; sum -= n - p + 1, p--);
			if (sum == k) {
				L(i, 1, p) cout << '0';
				L(i, p + 1, l - 1) cout << '1';
				cout << s;
				L(i, r + 1, len) cout << '0';
				cout << '\n';
				return;
			}
		}
	}
	cout << "Impossible\n";
}

int main() {
	int T;
	FileIO("string");
	for (qio(), cin >> testid >> T; T--; solve());
	return 0;
}
