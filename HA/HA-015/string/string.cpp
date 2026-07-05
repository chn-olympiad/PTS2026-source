#include <bits/stdc++.h>
#define fi first
#define se second
#define pii pair<int, int>
#define il inline
#define pb push_back
#define rep(i, a, b) for(int i = (a); i <= (b); ++ i)
#define qep(i, a, b) for(int i = (a); i >= (b); -- i)
using namespace std;

const int N = 1000005;
//const int INF = 1e9;
int n, k, a[N];
string s;

il int f(int n, int k) {
	if(k >= n) return (n - 1) * (k - n + 1) + n * (n - 1) / 2;
	else return k * (k + 1) / 2;
}

il int check(string ans) {
//	cout << ans << '\n';
	int l = ans.size(), p = 0;
	rep(i, 0, l - 1) {
		string tmp = "";
		rep(j, i, l - 1) {
			tmp += ans[j];
			if(tmp < s) p ++;
			if(p > k) break;
		}
		if(p > k) break;
	}
	return p;
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios :: sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int C, T; cin >> C >> T;
	while(T --) {
		cin >> n >> k >> s; 
		if(n == 1 && s[0] == '0') {
			cout << "Impossible\n";
			continue;
		}
		if(check(s) > k) {
			cout << "Impossible\n";
			continue;			
		}
		if(4 <= C && C <= 6) { 
			if(f(n, n) == k) cout << s << '\n';
			else if(f(n, n) > k) cout << "Impossible\n";
			else {
				int cnt = 0;
				while(1) {
					a[++ cnt] = f(n, cnt);	
					if(a[cnt] > k) break;
				}
				qep(i, cnt, 1) {
					if(k >= a[i]) {
						k -= a[i];
						int tmp = i;
						while(tmp --) cout << '0';
						if(k == 0) break;
						cout << '1';
					}
				}
				cout << '\n';
			}
			continue;
		}

		bool flag = 0;
		string ANS;
		rep(len, n, 15) {
			rep(i, 0, len - n) {
				int l = i, r = len - n - l;
				rep(p, 0, (1 << (l + r)) - 1) {
					vector <int> tmp; 
					rep(k, 0, l + r - 1) tmp.pb((p >> k) & 1);
					string L = "", R = "";
					rep(k, 0, l - 1) L = L + char(tmp[k] ^ 48);
					rep(k, l, (int)tmp.size() - 1) R = R + char(tmp[k] ^ 48);
					ANS = L + s + R;
					if(check(ANS) == k) {
						flag = 1; break;
					}
				}
				if(flag) break;
			}
			if(flag) break;		
		}
		if(flag) cout << ANS << '\n';
		else cout << "Impossible\n";
	} 
	return 0;
}
