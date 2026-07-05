#include <bits/stdc++.h>
using namespace std;

int c,t;
int n, k;
char s[205];

bool cmp(char s1[205], int len1, char s2[205], int len2) {
	for (int i = 0; i < min(len1, len2); ++i) {
		if (s1[i] != s2[i]) {
			return s1[i] < s2[i];
		}
	}
	return len1<len2;
}

bool check(char ans[205], int len) {
	if (len < n)
		return false;
	int dismatch = true;
	for (int i = 0; i+n-1 < len; ++i) {
		bool flg = true;
		for (int j = 0; j < n; ++j) {
			if (s[j]!=ans[i+j]) {
				flg = false;
				break;
			}
		}
		if (flg) {
			dismatch = false;
			break;
		}
	}
	if (dismatch) {
		return false;
	}

	int cnt = 0;
	for (int k = 1; k <= len; ++k) {
		char now[205];
		for (int i = 0; i+k-1<len; ++i) {
			for (int j = 0; j < k; ++j) {
				now[j] = ans[i+j];
			}
			if (cmp(now, k, s, n)) {
				++cnt;
			}
		}
	}
	return cnt == k;
}

char ans[205], len;
bool dfs(int x) {
	if (x > 15) {
		return false;
	}
	if (check(ans, x)) {
		len = x;
		return true;
	}
	ans[x] = '0';
	if (dfs(x+1)) {
		return true;
	}
	ans[x] = '1';
	if (dfs(x+1)) {
		return true;
	}
	return false;
}

int w[2005], v[2005], m;
int f[2005];
int last[2005][2005];
void build() {
	m = 0;
	while (++m) {
		w[m] = m+1;
		v[m] = m<n?(1+m)*m/2:(n-1)*(2*m-n+2)/2;
		if (v[m] > k)
			break;
	}
}
bool dp() {
	memset(f, 0x3f, sizeof(f));
	memset(last, 0, sizeof(last));
	f[0] = 0;
	for (int i = 1; i <= m; ++i) {
		for (int j = v[i]; j <= k; ++j) {
			if (f[j-v[i]]+w[i] < f[j]) {
				f[j] = f[j-v[i]]+w[i];
				last[i][j] = last[i][j-v[i]]+1;
			}
		}
	}
	/*
	for (int i = 1; i <= m; ++i) {
		cout << w[i] << " " << v[i] << endl;
	}
		for (int j = 1; j <= k; ++j) {
			if (f[j] == 0x3F3F3F3F) {
				printf("INF ");
			} else {
				printf("%d ", f[j]);
			}
		}
		puts("");
		cout << f[k]<<endl;

	*/
	if (f[k] == 0x3F3F3F3F) {
		return false;
	}

	for (int i = m; i >= n; --i) {
		if (last[i][k]) {
			return true;
		}
	}
	return false;
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	scanf("%d%d", &c, &t);
	while (~scanf("%d%d", &n, &k)) {
		scanf("%s", s);
		if (c>=1&&c<=3||c>6) {
			len = 0;
			dfs(0);
			for (int i = 0; i < len; ++i) {
				printf("%c", ans[i]);
			}
			if (!len) {
				puts("Impossible");
			} else {
				puts("");
			}
		} else if (c>=4 && c<=6) {
			build();
			if (!dp()) {
				puts("Impossible");
			} else {
				bool flg = false;
				for (int i = m, now = k; i >= 1; --i) {
					while (last[i][now]) {
						if (flg) {
							printf("1");
						}
						for (int j = 1; j <= i; ++j) {
							printf("0");
						}
						flg = true;
						now -= v[i];
					}
				}
				puts("");
			}
		}
	}

	return 0;
}
