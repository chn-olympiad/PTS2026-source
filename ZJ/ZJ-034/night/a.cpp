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

int testid;
const int N = 255;

int n, m, a[N << 1], b[N];
bool vis[N], visa[N];

namespace BF {
	void solve() {
		L(s, 0, (1 << (n - m)) - 1) {
			vi vec(a + 1, a + n + 1);
			L(i, 0, n - m - 1) {
				if (!(s >> i & 1)) {
					vi v(vec.begin() + 2, vec.end());
					v.pb(vec[0] ^ vec[1]);
					swap(vec, v);
				} else {
					vi v = vec;
					v.insert(v.begin(), v.back() ^ v[sz(v) - 2]);
					v.pop_back(), v.pop_back();
					swap(vec, v);
				}
			}
			if (vec == vi(b + 1, b + m + 1)) {
				cout << "Yes\n";
				L(i, 0, n - m - 1) cout << 1 + (s >> i & 1) << ' ';
				cout << '\n';
				return;
			}
		}
		cout << "No\n";
		return;
	}
}

void solve() {
	cin >> n >> m;
	int Xora = 0, Xorb = 0;
	L(i, 1, n) {
		cin >> a[i];
		Xora ^= a[i];
	}
	L(i, 1, m) {
		cin >> b[i];
		Xorb ^= b[i];
	}
	if (Xora != Xorb) {
		cout << "No\n";
		return;
	}
	if (m == 1) {
		cout << "Yes\n";
		L(_, 1, n - m) cout << "2 ";
		cout << '\n';
		return;
	}
	bool debug = 0;
	if (!debug && n - m <= 16) {
		BF::solve();
		return;
	} 
	L(i, 1, n) a[i + n] = a[i];
	L(i, 1, n) {
		int p = i, suc = 1;
		memset(vis, 0, sizeof vis);
		memset(visa, 0, sizeof visa);
		L(j, 1, m) {
			int Xor = 0;
			if (p >= i + n) {
				suc = 0;
//				cerr << "i = " << i << ": branch 1 when j = " << j << '\n';
				break;
			}
			int op = p;
			for (; p < i + n;) {
				Xor ^= a[p++];
				if (Xor == b[j]) break;
			}
			if (Xor != b[j]) {
				suc = 0;
//				cerr << "i = " << i << ": branch 2 when j = " << j << '\n';
//				cerr << "p = " << p << "; b[j] = " << b[j] << '\n';
				break;
			}
			vis[j] = p - op > 1;
			L(k, op, p - 1) visa[k - (k > n) * n] = vis[j];
		}
		auto check = [&](bool arr[], int len) {
			int pre = 0, suf = len + 1;
			for (; arr[pre + 1]; pre++);
			for (; arr[suf - 1]; suf--);
			if (pre == len) return true;
			int should = pre + len - suf + 1;
			L(j, 1, len) should -= arr[j];
			return should == 0;
		};
		suc &= check(visa, n) & check(vis, m);
		if (suc) {
			cout << "Yes\n";
			cerr << "i = " << i << '\n';
			L(_, 1, n - m) cout << "2 ";
			cout << '\n';
			return;
		}
	}
	cout << "No\n";
}

int main() {
	int T;
	FileIO("night");
	for (qio(), cin >> testid >> T; T--; solve());
	return 0;
}
