#include<bits/stdc++.h>
#define nmf(i,s,e) for(int i=s;i<=e;i++)
#define ref(i,s,e) for(int i=s;i>=e;i--)
using namespace std;
typedef long long LL;
typedef unsigned long long uLL;
int n, k;
string s;
bool check(string t) {
	int ls = s.size();
	int lt = t.size();
	if (ls > lt)return 0;
	bool flag = 0;
	nmf(i, 0, lt - ls) {
		if (t.substr(i, ls) == s) {
			flag = 1;
			break;
		}
	}
	if (!flag)return 0;
	int cnt = 0;
	nmf(l, 0, lt - 1) {
		nmf(r, l, lt - 1) {
			int len = r - l + 1;
			if ((t.substr(l, len)) < s)cnt++;
		}
	}
	if (cnt == k)return 1;
	return 0;
}
void solve() {
	cin >> n >> k;
	cin >> s;
	nmf(lt, n, 15) {
		nmf(i, 0, (1 << lt) -1) {
			string t = "";
			ref(j, lt - 1, 0) {
				if (i & (1 << j))t += '1';
				else t += '0';
			}
			if (check(t)) {
				cout << t << '\n';
				return;
			}
		}
	}
	cout << "Impossible\n";
}
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, T;
	cin >> c >> T;
	while (T--) {
		solve();
	}
	return 0;
}