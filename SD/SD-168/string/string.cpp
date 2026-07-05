#include <bits/stdc++.h>
using namespace std;
int n, k;
string str;

int check(const string &s, int l, int r) {
	for (int i = l; i <= r; i++) {
		if (s[i] < str[i - l]) {
			return -1;
		}
		if (s[i] > str[i - l]) {
			return 1;
		}
	}
	return (r - l + 1) - n;
}

void solve123() {
	queue<tuple<string, int, bool>> q;
	q.push(tuple<string, int, bool>{"", 0, false});
	while (!q.empty()) {
		auto t = q.front();
		q.pop();
		string s; int cnt; bool flag;
		tie(s, cnt, flag) = t;
		if (s.size() == 15) {
			continue;
		}
		
		string ns;
		int ncnt;
		bool nflag;
		for (int c = 0; c <= 1; c++) {
			ncnt = cnt;
			ns = s + char(c + 48);
			nflag = flag;
			for (int i = 0; i < ns.size(); i++) {
				int tmp = check(ns, i, ns.size() - 1);
				if (tmp < 0) {
					ncnt++;
					if (ncnt > k) break;
				} else if (tmp == 0) {
					nflag = true;
				}
			}
			if (ncnt > k) continue;
			if (ncnt == k && nflag) {
				cout << ns << endl;
				return;
			}
			q.push(tuple<string, int, bool>{ns, ncnt, nflag});
		}
	}
	cout << "Impossible" << endl;
}

int f[2020][2050], o[2020][2020];

int calc(int i) {
	if (i >= n) {
		return (n - 1) * i + (n - 1) - n * (n - 1) / 2;
	} else {
		return i * (i + 1) / 2;
	}
}

void solve456() {
	memset(f, 0x3f, sizeof f);
	f[0][0] = 0;
	int maxi = 0;
	for (int i = 1; ; i++) {
		int v = calc(i), w = i + 1;
		if (v > k) break;
		maxi = i;
		for (int j = 0; j <= k; j++) {
			o[i][j] = o[i - 1][j];
			f[i][j] = f[i - 1][j];
		}
		for (int j = v; j <= k; j++) {
			if (f[i][j - v] + w < f[i][j]) {
				f[i][j] = f[i][j - v] + w;
				o[i][j] = i;
			}
		}
	}
	bool fff = 0; int iii;
	int ii; int p, q = -1;
	string s;
	for (int i = n; i <= maxi; i++) {
		int qq = k - calc(i);
		if (qq < 0) continue;
		if (qq == 0) {
			fff = 1;
			iii = i;
		} else {
			if (q == -1 || f[maxi][q] > f[maxi][qq]) {
				q = qq;
				ii = i;
			}
		}
	}
	if (q == -1) {
		cout << "Impossible" << endl;
		return;
	}
	s = ""; 
	p = maxi;
	for (; q;) {
		s += '1';
		for (int i = 0; i < o[p][q]; i++) {
			s += '0';
		}
		q -= calc(o[p][q]);
		p = o[p][q];
	}
	if (fff) {
		for (int i = 1; i <= iii; i++) {
			cout << '0';
		}	
	} else {
		for (int i = 1; i <= ii; i++) {
			cout << '0';
		}
		cout << s;
	}
	cout << endl;
}


void solve789() {
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	int c, t;
	cin >> c >> t;
	while (t--) {
		cin >> n >> k;
		cin >> str;
		if (c <= 3) {
			solve123();
		} else if (4 <= c && c <= 6) {
			solve456();
		} else if (7 <= c && c <= 9) {
			solve789();
		} 
	}
	return 0;
}
