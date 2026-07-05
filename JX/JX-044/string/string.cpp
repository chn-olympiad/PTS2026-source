#include <cstdio>
#include <algorithm>
#include <queue>
using namespace std;
struct Node {
    int cnt, plen, k, type;
};
int c, T, n, K, tot;
int nxt[210], trans[210][2], icnt[210][2], kcnt[210][2];
char s[210], t[210], anss[100010];
queue<Node> q;
int dp[110][210][3010][2];
int last[110][210][3010][2];
int calci(int m) {
    int cnt = 0;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n && i + j - 1 <= m; j++) {
            if (t[i + j - 1] == s[j]) {
                continue;
            }
            if (t[i + j - 1] < s[j]) {
                ++cnt;
            }
            break;
        }
    }
    return cnt;
}
int calck(int m) {
    int cnt = 0;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j < n && i + j - 1 <= m; j++) {
            if (t[i + j - 1] == s[j]) {
                ++cnt;
            } else {
                break;
            }
        }
    }
    return cnt;
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d%d", &c, &T);
    while (T--) {
        scanf("%d%d", &n, &K);
        scanf("%s", s + 1);
        // trie.init();
        // for (int i = 1; i <= n; i++) {
        //     trie.insert(s + i);
        // }
        nxt[1] = 0;
        for (int i = 2; i <= n; i++) {
            nxt[i] = nxt[i - 1];
            while (nxt[i] && s[i] != s[nxt[i] + 1]) {
                nxt[i] = nxt[nxt[i]];
            }
            if (s[i] == s[nxt[i] + 1]) {
                ++nxt[i];
            }
        }
        for (int i = 0; i <= n; i++) {
            trans[i][0] = i;
            while (trans[i][0] && s[trans[i][0] + 1] != '0') {
                trans[i][0] = nxt[trans[i][0]];
            }
            if (s[trans[i][0] + 1] == '0') {
                ++trans[i][0];
            }
            trans[i][1] = i;
            while (trans[i][1] && s[trans[i][1] + 1] != '1') {
                trans[i][1] = nxt[trans[i][1]];
            }
            if (s[trans[i][1] + 1] == '1') {
                ++trans[i][1];
            }
            for (int j = 1; j <= i; j++) {
                t[j] = s[j];
            }
            int cnti = calci(i), cntk = calck(i);
            t[i + 1] = '0';
            icnt[i][0] = calci(i + 1) - cnti;
            kcnt[i][0] = calck(i + 1) - cntk;
            t[i + 1] = '1';
            icnt[i][1] = calci(i + 1) - cnti;
            kcnt[i][1] = calck(i + 1) - cntk;
            // printf("%d : %d %d %d : %d %d %d\n", i, trans[i][0], icnt[i][0], kcnt[i][0], trans[i][1], icnt[i][1], kcnt[i][1]);
        }
        for (int i = 0; i <= 100; i++) {
            for (int j = 0; j <= n; j++) {
                for (int k = 0; k <= K; k++) {
                    dp[i][j][k][0] = dp[i][j][k][1] = -1;
                }
            }
        }
        int ans = 1e9;
        Node tans;
        while (!q.empty()) {
            q.pop();
        }
        dp[0][0][0][0] = 0;
        q.push({0, 0, 0, 0});
        while (!q.empty()) {
            Node t = q.front();
            q.pop();
            // printf("%d %d %d %d : %d\n", t.cnt, t.plen, t.k, t.type, dp[t.cnt][t.plen][t.k][t.type]);
            if (t.type == 1 && t.k == K) {
                ans = dp[t.cnt][t.plen][t.k][t.type];
                tans = t;
                break;
            }
            int nxtdp = dp[t.cnt][t.plen][t.k][t.type] + 1;
            for (int i = 0; i < 2; i++) {
                int nxtc = t.cnt + icnt[t.plen][i];
                int nxtp = trans[t.plen][i];
                int nxtk = t.k + t.cnt + icnt[t.plen][i] + kcnt[t.plen][i];
                int nxtt = t.type || (nxtp == n);
                // printf("nxt %d : %d %d %d %d\n", i, nxtc, nxtp, nxtk, nxtt);
                if (nxtc <= 100 && nxtk <= K && dp[nxtc][nxtp][nxtk][nxtt] == -1) {
                    dp[nxtc][nxtp][nxtk][nxtt] = nxtdp;
                    if (t.type == 0) {
                        last[nxtc][nxtp][nxtk][nxtt] = (t.plen) << 1 | i;
                    } else {
                        last[nxtc][nxtp][nxtk][nxtt] = (t.plen + n + 1) << 1 | i;
                    }
                    q.push({nxtc, nxtp, nxtk, nxtt});
                }
            }
        }
        if (ans == 1e9) {
            printf("Impossible\n");
            continue;
        }
        // printf("%d\n", ans);
        tot = 0;
        while (true) {
            if (tans.cnt == 0 && tans.plen == 0 && tans.k == 0 && tans.type == 0) {
                break;
            }
            int lasttrans = last[tans.cnt][tans.plen][tans.k][tans.type] & 1;
            int lastplen = (last[tans.cnt][tans.plen][tans.k][tans.type] >> 1) % (n + 1);
            int lasttype = (last[tans.cnt][tans.plen][tans.k][tans.type] >> 1) / (n + 1);
            int lastk = tans.k - tans.cnt - kcnt[lastplen][lasttrans];
            int lastcnt = tans.cnt - icnt[lastplen][lasttrans];
            anss[++tot] = lasttrans + '0';
            tans = {lastcnt, lastplen, lastk, lasttype};
        }
        for (int i = tot; i >= 1; i--) {
            putchar(anss[i]);
        }
        putchar('\n');
    }
    return 0;
}
