#include <iostream>
#define int long long
#define endl '\n'
using namespace std;

const int N = 205;

int n, k;
string a, b, ans;
bool flag;

bool ck(string s, string str) {
	for(int i = 1; i < min(s.size(), str.size()); i++) {
		if(s[i] < str[i]) return 1;
		else if(s[i] > str[i]) return 0;
	}
	if(s.size() < str.size()) return 1;
	return 0;
}

bool check(int len) {
	bool res = 0;
	for(int i = 1; i <= len - n + 1; i++) {
		bool fla = 1;
		for(int j = i, k = 1; k <= n; j++, k++) {
			fla &= (b[j] == a[k]);
		}
		if(fla) {
			res = 1;
			break;
		}
	}
	if(!res) return 0;
	int cnt = 0;
	for(int i = 1; i <= len; i++) {
		string s = "0";
		for(int j = i; j <= len; j++) {
			s += b[j];
//			cout << s << ' ' << ck(s, a) << endl;
			if(ck(s, a)) cnt++;
		}
	}
	return cnt == k;
}

void dfs(int x, int len) {
	if(flag) return;
	if(x == len + 1) {
//		if(a == " 1" && b == "0100000000000000") {
//			cout << "debug" << endl;
//			cout << b << endl << len << endl;
//			cout << check(len) << endl;
//		}
		if(check(len)) {
			flag = 1;
//			cout << "debug " << b << endl;
			ans = b;
		}
		return;
	}
	b[x] = '0';
	dfs(x + 1, len);
	b[x] = '1';
	dfs(x + 1, len);
}

void subtaskA() {
	cin >> n >> k >> a;
	a = "0" + a;
	b = "0";
	for(int i = 1; i <= 15; i++) b += ' ';
	for(int i = a.size(); i <= 15; i++) {
		flag = 0;
		dfs(1, i);
		if(flag) {
			for(int j = 1; j <= i; j++) cout << ans[j];
			cout << endl;
			return;
		} 
	}
	cout << "Impossible" << endl;
}

int calc(int m) {
	int res = (m + m - n) * (n - 1) / 2;
//	for(int j = 0; j < n - 1; j++) res += m - j;
	return res;
}

void subtaskB() {
	cin >> n >> k >> a;
	if((n + 1) * n / 2 > k) {
		cout << "Impossible" << endl;
		return;
	}
	string ans = a, ans2;
	int m = n, res = 0, tmp = -1, tmpres;
	bool flaaa = 1;
	while(1) {
		while(1) {
			m++;
			if(m < n) {
				if(res + (m + 1) * m / 2 > k) {
					m--;
//					cout << res << endl;
					break;
				}
			}
			else {
				if(res + calc(m) > k) {
					m--;
//					cout << res << endl;
					break;
				}
			}
			ans += '0';
		}
		if(m >= n) {
			res += calc(m);
		}
		else res += (m + 1) * m / 2;
		if(tmp == -1) {
			tmp = m;
			tmpres = res;
			ans2 = ans;
			ans2.pop_back();
		}
		if(res == k) {
//			cout << ans << endl;
			break;
		}
		ans += '1';
		m = 0;
	}
	tmp--;
	m = 0;
	res = calc(tmp);
	ans2 += '1';
	while(1) {
		while(1) {
			m++;
			if(m < n) {
				if(res + (m + 1) * m / 2 > k) {
					m--;
//					cout << res << endl;
					break;
				}
			}
			else {
				if(res + calc(m) > k) {
					m--;
//					cout << res << endl;
					break;
				}
			}
			ans2 += '0';
		}
		if(m >= n) {
			res += calc(m);
		}
		else res += (m + 1) * m / 2;
		if(res == k) {
			break;
		}
		ans2 += '1';
		m = 0;
	}
//	cout << ans2 << endl;
	if(ans.size() < ans2.size()) cout << ans << endl;
	else cout << ans2 << endl;
}

void subtaskC() {
	cin >> n >> k >> a;
	if((n + 1) * n / 2 > k) {
		cout << "Impossible" << endl;
		return;
	}
	int i = n;
	while((i + 1) * i / 2 < k) {
		i++;
	}
	int tmp = (i + 1) * i / 2 - k - 1;
//	cout << k << ' ' << i << ' ' << tmp << endl;
	int pos = i - tmp - n;
//	cout << pos << endl;
	string ans = "";
	for(int j = 1; j < pos; j++) ans += '0';
	for(int j = 1; j <= n; j++) ans += '1';
	for(int j = pos + n + 1; j <= i; j++) ans += '0';
	cout << ans << endl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, t;
	cin >> c >> t;
	if(c <= 3) {
		while(t--) subtaskA();
	}
	else if(4 <= c && c <= 6) {
		while(t--) subtaskB();
	}
	else {
		while(t--) subtaskC();
	}
	else {
		while(t--) subtaskA();
	}
	return 0;
}
