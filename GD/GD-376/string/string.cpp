#include<bits/stdc++.h>
using namespace std;
#define rep(i,j,k) for(int i=(j);i<=(k);i++)
#define per(i,j,k) for(int i=(j);i>=(k);i--)
inline int read();
const int N = 210;
int c, _, n, k;
char ch[N], t[N], ans[N];
int le = -1;
bool check(int len) {
	bool ok = false;
	rep(i, 0, len - n) {
		bool flag = true;
		rep(j, 0, n - 1) {
			if (t[i + j] != ch[j]) {
				flag = false;
				break;
			}
		}
		if (flag) {
			ok = true;
			break;
		}
	}
	if (!ok) return false;
	int cnt = 0;
	rep(l, 0, len - 1) {
		rep(r, l, len - 1) {
			int les = 0;
			rep(i, 0, n - 1) {
				if (l + i > r) {
					les = -1;
					break;
				}
				if (t[l + i] != ch[i]) {
					if (t[l + i] < ch[i]) les = -1;
					else les = 1;
					break;
				}
			}
			if (les == -1) cnt++;
		}
	}
	if (cnt == k) return true;
	else return false;
}
void dfs(int len) {
	if (len > 15) return;
//	if(len==2){
//		cout<<t<<' '<<check(len)<<endl;
//	}
	if (check(len)) {
		if (le == -1 || len < le) {
			le = len;
			rep(i, 0, len) ans[i] = t[i];
		}
	}
	t[len] = '1';
	dfs(len + 1);
	t[len] = '0';
	dfs(len + 1);
	t[len] = 0;
	return;
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> _;
	while (_--) {
		cin >> n >> k >> ch;
		le = -1;
		dfs(0);
		if (~le) cout << ans << endl;
		else puts("Impossible");
		ans[0] = 0;
	}
	return 0;
}
inline int read() {
	int f = 1, w = 0, ch = getchar();
	for (; !isdigit(ch); ch = getchar()) if (ch == '-') f = -1;
	for (; isdigit(ch); ch = getchar()) w = w * 10 + (ch ^ 48);
	return f * w;
}
