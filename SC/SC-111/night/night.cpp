#include <cstdio>
#include <vector>
#include <bitset>
#include <algorithm>

int read() {
	int num = 0;
	char c = getchar();
	while (c < '0' || c > '9') {
		c = getchar();
	}
	while (c >= '0' && c <= '9') {
		num = num * 10 + (c & 15), c = getchar();
	}
	return num;
}

int n, m, a[250], b[250], pre[501];
bool f[10][251][251];
std::vector<int> ans;
std::bitset<251> g[500][500][10], h[500];

void init() {
    n = read(), m = read();
    for (int i = 0; i < n; i ++) {
        a[i] = read();
    }
    for (int i = 0; i < m; i ++) {
        b[i] = read();
    }
	return;
}

void deal() {
    for (int i = 0; i < n; i ++) {
        pre[i + 1] = pre[i] ^ a[i];
    }
    for (int i = 0; i < n; i ++) {
        pre[i + n + 1] = pre[i + n] ^ a[i];
    }
    for (int i = 0; i < n; i ++) {
        for (int j = i + 1; j < n; j ++) {
            for (int d = 0; d < 10; d ++) {
                g[i][j][d].reset();
                if (!f[d][0][j - i]) {
                    continue;
                }
                for (int k = 0; k < m; k ++) {
                    if ((pre[i] ^ pre[j]) == b[k]) {
                        g[i][j][d][k] = 1;
                    }
                }
            }
        }
        for (int j = n; j <= i + n; j ++) {
            for (int d = 0; d < 10; d ++) {
                g[i][j][d].reset();
                if (!f[d][n - i][j - n]) {
                    continue;
                }
                for (int k = 0; k < m; k ++) {
                    if ((pre[i] ^ pre[j]) == b[k]) {
                        g[i][j][d][k] = 1;
                    }
                }
            }
        }
    }
    for (int i = n; i < (n << 1); i ++) {
        for (int j = i + 1; j < (n << 1); j ++) {
            for (int d = 0; d < 10; d ++) {
                g[i][j][d].reset();
                if (!f[d][0][j - i]) {
                    continue;
                }
                for (int k = 0; k < m; k ++) {
                    if ((pre[i] ^ pre[j]) == b[k]) {
                        g[i][j][d][k] = 1;
                    }
                }
            }
        }
    }
    for (int i = 0; i < n; i ++) {
        for (int d = 0; d < 9; d ++) {
            for (int j = i; j <= i + n; j ++) {
                h[j].reset();
            }
            h[i][0] = 1;
            for (int j = i; j < i + n; j ++) {
                for (int k = j + 1; k <= i + n; k ++) {
                    h[k] |= (h[j] & g[j][k][d + (k >= n)]) << 1;
                }
            }
            if (h[i + n][m]) {
                std::vector<std::pair<int, std::pair<int, int>>> periods;
                int r = i + n, ind = -1;
                for (int j = m - 1; ~j; j --) {
                    for (int l = r - 1; ~l; l --) {
                        if (h[l][j] && g[l][r][d + (r >= n)][j]) {
                            if (r < n || l >= n) {
                                periods.push_back({d + (r >= n), {0, r - l}});
                            } else {
                                ind = periods.size(), periods.push_back({d + 1, {n - l, r - n}});
                            }
                            r = l;
                            break;
                        }
                    }
                }
                while (periods[ind].first) {
                    int d = periods[ind].first, l = periods[ind].second.first, r = periods[ind].second.second;
                    while (1) {
                        if (l >= 2 && f[d][l - 2][r + 1]) {
                            ans.push_back(2), l -= 2, r ++;
                        } else if (r >= 2 && f[d][l + 1][r - 2]) {
                            ans.push_back(1), l ++, r -= 2;
                        } else {
                            periods[ind] = {d - 1, {0, l}};
                            break;
                        }
                    }
                    ind = (ind ? (ind - 1) : (m - 1));
                }
                return;
            }
        }
    }
    return;
}

void calculate() {
    if (n == m) {
        int flag = 1;
        for (int i = 0; i < n; i ++) {
            if (a[i] ^ b[i]) {
                flag = 0;
                break;
            }
        }
        if (flag) {
            printf("Yes\n\n");
        } else {
            printf("No\n");
        }
        return;
    }
    ans.clear(), deal();
    if (ans.size()) {
        printf("Yes\n");
        for (int i: ans) {
            printf("%d ", i);
        }
        printf("\n");
        return;
    }
    for (int i = 0; i < (n >> 1); i ++) {
        a[i] ^= a[n - i - 1] ^= a[i] ^= a[n - i - 1];
    }
    for (int i = 0; i < (m >> 1); i ++) {
        b[i] ^= b[m - i - 1] ^= b[i] ^= b[m - i - 1];
    }
    deal();
    if (ans.size()) {
        printf("Yes\n");
        for (int i: ans) {
            printf("%d ", i ^ 3);
        }
        printf("\n");
        return;
    }
    printf("No\n");
	return;
}

void start() {
    f[0][0][1] = 1;
    for (int d = 1; d < 10; d ++) {
        for (int sm = 1; sm <= 250; sm ++) {
            for (int l = 0, r = sm; l <= sm; l ++, r --) {
                if (l >= 2) {
                    f[d][l][r] |= f[d][l - 2][r + 1];
                }
                if (r >= 2) {
                    f[d][l][r] |= f[d][l + 1][r - 2];
                }
                if (d && !r) {
                    f[d][l][r] |= f[d - 1][0][l];
                }
            }
        }
    }
    return;
}

void solve() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	start(), read();
	int T = read();
	while (T --) {
		init(), calculate();
	}
	return;
}

int main() {
	solve();
	return 0;
}