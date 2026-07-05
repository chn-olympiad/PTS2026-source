#include <cstdio>
#include <queue>
#include <stack>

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

int get() {
    char c = getchar();
    while ((c ^ '0') && (c ^ '1')) {
        c = getchar();
    }
    return (c == '1');
}

struct State {
    int pre, now, sm;
    bool flag;
};

int n, K, a[200], kmp[201], to[200][2], cnt[200], f[200][2], g[200][2], frm[96032000];
bool op[96032000];

void init() {
    n = read(), K = read();
    for (int i = 0; i < n; i ++) {
        a[i] = get();
    }
    int ind = -1;
    kmp[0] = -1;
    for (int i = 0; i < n;) {
        if ((!~ind) || a[i] == a[ind]) {
            kmp[++ i] = ++ ind;
        } else {
            ind = kmp[ind];
        }
    }
    for (int i = 0; i < n; i ++) {
        cnt[i] = 0;
        for (int j = i; j; j = kmp[j]) {
            cnt[i] ++;
        }
        to[i][a[i]] = ((i == n - 1) ? kmp[n] : (i + 1)), g[i][a[i]] = (i == n - 1);
        f[i][0] = f[i][1] = g[i][a[i] ^ 1] = 0;
        for (int j = i; ~j; j = kmp[j]) {
            f[i][0] += a[j];
        }
        int ind = i;
        while ((~ind) && a[ind] == a[i]) {
            ind = kmp[ind];
        }
        to[i][a[i] ^ 1] = ind + 1;
    }
    for (int i = 0; i < 160 * n * (K + 1); i ++) {
        frm[i] = -1;
    }
	return;
}

void calculate() {
    std::queue<int> Q;
    Q.push(0);
    int st, flag, sm, now, pre, nxt_pre, nxt_now, nxt_sm, nxt_flag, nxt_st;
    while (!Q.empty()) {
        st = pre = Q.front(), flag = pre & 1, pre = pre >> 1;
        sm = pre % (K + 1), pre = pre / (K + 1), now = pre % n, pre = pre / n;
        if (sm == K && flag) {
            break;
        }
        Q.pop();
        for (int i = 0; i < 2; i ++) {
            nxt_pre = pre + f[now][i], nxt_now = to[now][i];
            nxt_sm = sm + nxt_pre + cnt[nxt_now], nxt_flag = flag | g[now][i];
            if (nxt_sm > K) {
                continue;
            }
            nxt_st = ((nxt_pre * n + nxt_now) * (K + 1) + nxt_sm) << 1 | nxt_flag;
            if (!~frm[nxt_st]) {
                frm[nxt_st] = st, op[nxt_st] = i, Q.push(nxt_st);
            }
        }
    }
    if (Q.empty()) {
        printf("Impossible\n");
        return;
    }
    std::stack<int> ans;
    for (int i = st; i; i = frm[i]) {
        ans.push(op[i]);
    }
    while (!ans.empty()) {
        putchar(ans.top() | 48), ans.pop();
    }
    putchar('\n');
	return;
}

void solve() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	read();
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