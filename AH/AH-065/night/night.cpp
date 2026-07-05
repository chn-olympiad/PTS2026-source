#include <bits/stdc++.h>
using namespace std;

int c,t;
int n, m;
int a[255], b[255];
int now[255][255];
stack<int> ope;
bool dfs(int x) {
	if (x == m) {
		bool flg = true;
		for (int i=1; i<=m; ++i) {
			if (now[x][i] != b[i])
				flg = false;
		}
		return flg;
	}
	ope.push(1);
	for (int i = 1; i <= x-2; ++i) {
		now[x-1][i] = now[x][i+2];
	}
	now[x-1][x-1] = now[x][1]^now[x][2];
	if (dfs(x-1))
		return true;
	ope.pop();
	ope.push(2);
	for (int i = 2; i <= x-1; ++i) {
		now[x-1][i] = now[x][i-1];
	}
	now[x-1][1] = now[x][x-1]^now[x][x];
	if (dfs(x-1))
		return true;
	ope.pop();
	return false;
}

void print(int cnt) {
	if (cnt == 0)
		return;
	printf("2");
	print(cnt-1);
	printf("21");
}
void print2(int cnt) {
	printf("2");
	print(cnt-1);
	printf("2");
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);

	scanf("%d%d", &c, &t);
	if (c==1||c==2) {
		while (t--) {
			scanf("%d%d", &n, &m);
			for (int i = 1; i <= n; ++i) {
				scanf("%d", &now[n][i]);
			}
			for (int i = 1; i <= m; ++i) {
				scanf("%d", &b[i]);
			}
			if (!dfs(n)) {
				puts("No");
			} else {
				puts("Yes");
				vector<int> ans;
				while (!ope.empty()) {
					ans.push_back(ope.top());
					ope.pop();
				}
				for (int i = int(ans.size())-1; i>=0; --i) {
					printf("%d ", ans[i]);
				}
				puts("");
			}
		}
	} else if (c == 3) {
		while (t--) {
			scanf("%d%d", &n, &m);
			int a, x = 0;
			for (int i = 1; i <= n; ++i) {
				scanf("%d", &a);
				x ^= a;
			}
			scanf("%d", &a);
			if (a==x) {
				puts("Yes");
				for (int i = 1; i <= n-m; ++i) {
					printf("1 ");
				}
				puts("");
			}
		}
	} else if (c>=7&&c<=11) {
		while (t--) {
			scanf("%d%d", &n, &m);
			for (int i = 1; i <= n; ++i) {
				scanf("%d", &a[i]);
			}
			for (int i = 1; i <= m; ++i) {
				scanf("%d", &b[i]);
			}
			if ((n-m)%3) {
				puts("test");
				puts("No");
			} else {
				bool flg = true;
				int cnt[255]={};
				for (int i=4, j=4; i<=n&&j<=m; ++j) {
					int now = a[i];
					while (now != a[j]) {
						if (i+3<=n) {
							now^=a[i+1]^a[i+2]^a[i+3];
							i+=3;
							++cnt[j];
						} else {
							flg = false;
							break;
						}
					}
					if (cnt[j]==0&&cnt[j-1]!=0) {
						flg = false;
						break;
					}
				}
				if (!flg) {
					puts("No");
				} else {
					puts("Yes");
					int tot = 0;
					for (int j=m; j>=4; --j) {
						if (cnt[j] == 0) {
							break;
						}
						++tot;
						print2(cnt[j]);
					}
					for (int i = 1; i <= tot; ++i) {
						printf("1");
					}
					puts("");
				}
			}
		}
	} else {
        while (t--) {
			scanf("%d%d", &n, &m);
			for (int i = 1; i <= n; ++i) {
				scanf("%d", &now[n][i]);
			}
			for (int i = 1; i <= m; ++i) {
				scanf("%d", &b[i]);
			}
			if (!dfs(n)) {
				puts("No");
			} else {
				puts("Yes");
				vector<int> ans;
				while (!ope.empty()) {
					ans.push_back(ope.top());
					ope.pop();
				}
				for (int i = int(ans.size())-1; i>=0; --i) {
					printf("%d ", ans[i]);
				}
				puts("");
			}
		}
	}

	return 0;
}
