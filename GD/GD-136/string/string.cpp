#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
#define pb push_back
#define fi first
#define se second
const int N = 5005, mod = 998244353;

int subid;
ll n, k;
string s;
//构造最短的字符串t，t恰好有k个子串<s 

namespace SLV123 { //15pts
	int d;
	string t;
	bool flg;
	bool check() {
		if (t.find(s) == string::npos)
			return false;
		int cnt = 0;
		for (int i = 0; i < d; i++)
			for (int len = 1; i + len - 1 < d; len++) {
				if (t.substr(i, len) < s)
					cnt++;
				if (cnt > k)
					return false;
			}
		return cnt == k;
	}
	void dfs(int x) {
		if (flg)
			return ;
		if (x == d) {
			if (check()) {
				cout << t.substr(0, d) << '\n';
				flg = true;
			}
			return ;
		}
		t[x] = '0';
		dfs(x + 1);
		t[x] = '1';
		dfs(x + 1);
	}
	
	void slv() {
		t.clear();
		for (int i = 1; i <= 15; i++)
			t += '0';
		flg = false;
		for (d = 1; d <= 15; d++) {
			dfs(0);
			if (flg)
				break;
		}
		if (!flg)
			cout << "Impossible\n";
	}
}
int cal(int d) {
	return d * (d + 1) / 2;
}
namespace SLV456 { //全0,15pts 
	int dp[505];
	string best[505];
	void prework() {
		memset(dp, 0x3f, sizeof dp);
		dp[0] = 0;
		best[0] = "";
		for (int i = 1; i <= 500; i++) {
			for (int j = 1; j < n && cal(j) <= i; j++) {
				int cst = j + (i == cal(j) ? 0 : 1 + dp[i - cal(j)]);
				if (cst < dp[i]) {
					dp[i] = cst;
					best[i] = "";
					for (int k = 1; k <= j; k++)
						best[i] += '0';
					if (i > cal(j)) {
						best[i] += '1';
						best[i] = best[i] + best[i - cal(j)];
					}
				}
			}
		}
	}
	
	string t;
	void slv() {
		if (n * (n + 1) / 2 - 1 > k) {
			cout << "Impossible\n";
			return ;
		}
		if (k == n * (n + 1) / 2 - 1) {
			cout << s << '\n';
			return ;
		}
		prework();
		t = s;
		k -= n * (n + 1) / 2 - 1;
		
		if (k % (n - 1) == 0) {
			while (k)
				k -= (n - 1), t += '0';
			cout << t << '\n';
			return ;
		}
		
		int len = -1, ptr, mn = 0x3f3f33f;
		while (k >= n - 1) {
			if (k <= 500) {
				if (dp[k] + t.size() + 1 < mn)
					len = t.size(), mn = dp[k] + t.size() + 1, ptr = k;
			}
			
			t += '0';
			k -= (n - 1);
		}
		
		t = "";
		for (int i = 1; i <= len; i++)
			t += '0';
		t += '1';
		t = t + best[k];
		
		cout << t << "\n";
	}
}

namespace SLV789 { //全1,15pts 
	string t;
	int cal2(int d) {
		if (d < s.size())
			return d * (d + 1) / 2;
		return (n - 1) * n / 2 + (n - 1) * (d - (n - 1));
	}
	ll ccc(ll l1, ll l2, ll l3) {
		ll res = 0;
		res += l3 * (l3 + 1) / 2;
		res += cal2(l2); //全1
		res += (s.size() - 1)  * l3;
		res += l1 * (l1 + 1) / 2 + (l2 + l3) * l1;
		return res;
	}
	void slv() {
		if (cal(s.size()) - 1 > k) {
			cout << "Impossible\n";
			return ;
		}
		if (cal(s.size() - 1) == k) {
			cout << s << '\n';
			return ;
		}
		int mn = 0x3f3f3f3f, ml1, ml2, ml3;
		for (int l1 = 0; l1 <= 500; l1++)
			for (int l2 = s.size(); l2 <= 500; l2++) {
				for (int l3 = 0; l3 <= 500; l3++) {
					if (ccc(l1, l2, l3) == k && l1 + l2 + l3 < mn) {
						mn = l1 + l2 + l3;
						ml1 = l1, ml2 = l2, ml3 = l3;
					}
				}
			}
		if (mn == 0x3f3f3f3f) {
			cout << "Impossible\n";
			return ;
		}
		for (int i = 1; i <= ml1; i++)
			cout << '0';
		for (int i = 1; i <= ml2; i++)
			cout << "1";
		for (int i = 1; i <= ml3; i++)
			cout << '0';
		cout << '\n';
	}
}

void slv() {
	cin >> n >> k >> s;
	
	if (subid <= 3) {
		SLV123::slv();
		return ;
	}
	if (subid <= 6) {
		SLV456::slv();
		return ;
	}
	if (subid <= 9) {
		SLV789::slv();
		return ;
	}
}

signed main() {
//	freopen("1.in", "r", stdin); 
//	freopen("1.out", "w", stdout);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	
	int T = 1;
	cin >> subid >> T;
	while (T--)
		slv();
	return 0;
}
