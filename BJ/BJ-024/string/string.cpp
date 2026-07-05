

#include <cstdio>
#include <vector>
#include <bitset>
#include <ctime>

using namespace std;

struct ACAM {
    struct Node {
        int s[2];
        int lnk;
        int v1, v2;
        bool f;
    } tr[80009];
    int idx, lst;
    void Init () {
        for (int i = 0; i <= idx; i++) tr[i] = {0, 0, 0, 0, 0, 0};
        idx = lst = 0;
    }
    void Add (bool c) {
        if (!tr[lst].s[c]) tr[lst].s[c] = ++idx;
        lst = tr[lst].s[c];
    }
    void Set (int v1, int v2, bool f) {tr[lst].v1 += v1, tr[lst].v2 += v2, tr[lst].f |= f, lst = 0;}
    int q[80009], hh, tt;
    vector<int> E[80009];
    void Dfs (int x) {
        for (int v : E[x]) tr[v].v1 += tr[x].v1, tr[v].v2 += tr[x].v2, tr[v].f |= tr[x].f, Dfs(v);
    }
    void Build () {
        hh = 0, tt = -1;
        if (tr[0].s[0]) q[++tt] = tr[0].s[0];
        if (tr[0].s[1]) q[++tt] = tr[0].s[1];
        int t, v;
        while (hh <= tt) {
            t = q[hh++];
            if (v = tr[t].s[0]) {
                tr[v].lnk = tr[tr[t].lnk].s[0];
                q[++tt] = v;
            }
            else tr[t].s[0] = tr[tr[t].lnk].s[0];
            if (v = tr[t].s[1]) {
                tr[v].lnk = tr[tr[t].lnk].s[1];
                q[++tt] = v;
            }
            else tr[t].s[1] = tr[tr[t].lnk].s[1];
        }
        for (int i = 0; i <= idx; i++) E[i].clear();
        for (int i = 1; i <= idx; i++) E[tr[i].lnk].push_back(i);
        Dfs(0);
    }
} acam;
int C, T;
int N, K;
char S[209];
bitset<3009> tf;
struct F {
    bitset<3009> f[2];
}; vector<vector<F> > f;
vector<F> nl;
int n;
char res[300009];

int main () {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d%d", &C, &T);
    while (T--) {
        for (int i = 0; i <= n; i++) res[i] = 0;
        scanf("%d%d", &N, &K);
        scanf("%s", S + 1);
        if (N == 1 && S[1] == '0') {puts("Impossible"); continue;}
        int t; int c = 0;
        for (int i = 1; i <= N; i++) {
            t = 0;
            for (int j = i; j <= N; j++)
                if (t) c++;
                else if (S[j] != S[j - i + 1]) {
                    if (S[j] > S[j - i + 1]) break;
                    t = 1, c++;
                }
                else if (j - i + 1 != N) c++;
        }
        if (c > K) {puts("Impossible"); continue;}
        acam.Init();
        for (int i = 1; i <= N; i++) {
            for (int j = i; j; j--) acam.Add(S[j] - '0');
            if (i < N) acam.Set(1, 0, 0);
            else acam.Set(0, 0, 1);
            if (S[i] == '1') {
                acam.Add(0);
                for (int j = i - 1; j; j--) acam.Add(S[j] - '0');
                acam.Set(2 - i, 1, 0);
            }
        }
        acam.Build();
        nl.resize(acam.idx + 1);
        f.clear();
        f.push_back(nl);
        f[0][0].f[0].set(0);
        n = 1;
        bool af = 0;
        int id, k;
        if (C <= 15) {
            while (n <= K) {
                f.push_back(nl);
                for (int j = 0; j <= acam.idx; j++) {
                    tf = f[n - 1][j].f[0] | f[n - 1][j].f[1];
                    if (tf.any()) {
                        t = acam.tr[j].s[0];
                        c = acam.tr[t].v1 + acam.tr[t].v2 * (n - 1);
                        if (c <= K) {
                            if (acam.tr[t].f) f[n][t].f[1] |= (tf << c);
                            else f[n][t].f[0] |= (f[n - 1][j].f[0] << c), f[n][t].f[1] |= (f[n - 1][j].f[1] << c);
                        }
                        t = acam.tr[j].s[1];
                        c = acam.tr[t].v1 + acam.tr[t].v2 * (n - 1);
                        if (c <= K) {
                            if (acam.tr[t].f) f[n][t].f[1] |= (tf << c);
                            else f[n][t].f[0] |= (f[n - 1][j].f[0] << c), f[n][t].f[1] |= (f[n - 1][j].f[1] << c);
                        }
                    }
                }
                for (int j = 0; j <= acam.idx; j++)
                    if (f[n][j].f[1].test(K)) {
                        af = 1, k = K, id = j;
                        break;
                    }
                if (af) break;
                n++;
            }
        }
        else {
            clock_t s = clock();
            while (n <= K) {
                f.push_back(nl);
                for (int j = 0; j <= acam.idx; j++) {
                    tf = f[n - 1][j].f[0] | f[n - 1][j].f[1];
                    if (tf.any()) {
                        t = acam.tr[j].s[0];
                        c = acam.tr[t].v1 + acam.tr[t].v2 * (n - 1);
                        if (c <= K) {
                            if (acam.tr[t].f) f[n][t].f[1] |= (tf << c);
                            else f[n][t].f[0] |= (f[n - 1][j].f[0] << c), f[n][t].f[1] |= (f[n - 1][j].f[1] << c);
                        }
                        t = acam.tr[j].s[1];
                        c = acam.tr[t].v1 + acam.tr[t].v2 * (n - 1);
                        if (c <= K) {
                            if (acam.tr[t].f) f[n][t].f[1] |= (tf << c);
                            else f[n][t].f[0] |= (f[n - 1][j].f[0] << c), f[n][t].f[1] |= (f[n - 1][j].f[1] << c);
                        }
                    }
                }
                for (int j = 0; j <= acam.idx; j++)
                    if (f[n][j].f[1].test(K)) {
                        af = 1, k = K, id = j;
                        break;
                    }
                if (af) break;
                n++;
                if (1.0 * (clock() - s) / CLOCKS_PER_SEC > 0.8) break;
            }
        }
        if (!af) {puts("Impossible"); continue;}
        for (int i = n - 1; i >= 0; i--)
            for (int j = 0; j <= acam.idx && !res[n - 1 - i]; j++) {
                tf = f[i][j].f[0] | f[i][j].f[1];
                if (tf.any()) {
                    t = acam.tr[j].s[0];
                    if (t == id) {
                        c = acam.tr[t].v1 + acam.tr[t].v2 * i;
                        if (c <= k) {
                            if (acam.tr[t].f) {
                                if (af == 1 && tf.test(k - c)) {
                                    if (f[i][j].f[0].test(k - c)) af = 0;
                                    else af = 1;
                                    id = j, k -= c;
                                    res[n - 1 - i] = '0';
                                }
                            }
                            else {
                                if (f[i][j].f[af].test(k - c)) id = j, k -= c, res[n - 1 - i] = '0';
                            }
                        }
                    }
                    if (!res[n - 1 - i]) {
                        t = acam.tr[j].s[1];
                        if (t == id) {
                            c = acam.tr[t].v1 + acam.tr[t].v2 * i;
                            if (c <= k) {
                                if (acam.tr[t].f) {
                                    if (af == 1 && tf.test(k - c)) {
                                        if (f[i][j].f[0].test(k - c)) af = 0;
                                        else af = 1;
                                        id = j, k -= c;
                                        res[n - 1 - i] = '1';
                                    }
                                }
                                else {
                                    if (f[i][j].f[af].test(k - c)) id = j, k -= c, res[n - 1 - i] = '1';
                                }
                            }
                        }
                    }
                }
            }
        printf("%s\n", res);
    }
    return 0;
}