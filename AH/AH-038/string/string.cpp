/*
Win@2026SX_Day1#AK!

有一束光 那瞬间 是什么痛得刺眼
你的视线 是谅解 为什么舍不得熄灭
我逆着光 却看见

那是泪光 那力量 我不想再去抵挡
面对希望 逆着光 感觉爱存在的地方
一直就在 我身旁

我以为我能后退
反复证明 这份爱 有多不对
*/

#include <bits/stdc++.h>

using namespace std;

const int N = 210;

int n, k;
int bel[N * N];
char s[N];

namespace bf {
void work () {
    scanf ("%d%d", &n, &k);
    scanf ("%s", s); int A = 0;
    for (int i = 0; i < n; i ++) A |= (s[i] - '0') << i;
    for (int len = n; len <= 15; ++ len) {
        for (int msk = 0; msk < (1 << len) - 1; msk ++) {
            bool flag = false;
            for (int st = 0; st <= len - n; st ++) if ( ((msk >> st) & A) == A) flag = true;
            if (!flag) continue;
            int cnt = 0;
            for (int l = 0; l < len; l ++) {
                bool flag = false;
                for (int r = l; r < len; r ++) {
                    int dmsk = msk >> r & 1, dA = A >> r - l & 1;
                    if (flag) ++ cnt;
                    else if (dmsk > dA) break ;
                    else if (dmsk < dA) flag = true, ++ cnt; 
                    else if (r - l + 1 < n) ++ cnt;
                }
            }
            if (cnt == k) {
                for (int i = 0; i < len; i ++) putchar ((msk >> i & 1) + '0');
                puts ("");
                return ;
            }
        }
    }
    puts ("Impossible");
}

int main (int t) {
    while (t --) work ();
    return 0;
}
}

void chmin (int& x, int y) { x = min (x, y); }

namespace full0 {

char ans[N];
int f[2010][2], len;
pair <int, int> lst[2010][2];

void dfs (pair <int, int> state) {
    if (state == make_pair (0, 0)) return ;
    dfs (lst[ state.first ][ state.second ]);
    if (state.second) {
        ans[len ++] = '1';
        int j = bel[state.first - lst[state.first][state.second].first];
        while (j --) ans[len ++] = '0';
    } else ans[len ++] = '0';
}

void work () {
    scanf ("%d%d", &n, &k); len = n;
    scanf ("%s", s); for (int i = 0; i < n; i ++) ans[i] = s[i];
    if (n * (n - 1) / 2 + n - 1 > k) return puts ("Impossible"), void ();
    int more = k - n * (n - 1) / 2 - n + 1;
    memset (f, 0x3f, sizeof f);
    f[0][0] = n;
    for (int i = 0; i < more; i ++) {
        for (int j = 1; j <= n - 1; j ++) {
            int trans = i + j * (j + 1) / 2;
            // if (f[i][1])
            // if (more == 1979) fprintf (stderr, "trans of [%d, %d] is %d\n", i, j, trans);
            if (trans > more) break ; 
            if (f[trans][1] > f[i][1] + j + 1) {
                lst[trans][1] = {i, 1};
                f[trans][1] = f[i][1] + j + 1;
            }
            if (f[trans][1] > f[i][0] + j + 1) {
                lst[trans][1] = {i, 0};
                f[trans][1] = f[i][0] + j + 1;
            }
        }
        if (i + n - 1 <= more) {f[i + n - 1][0] = f[i][0] + 1; lst[i + n - 1][0] = {i, 0}; } 
    }
    pair <int, int> state = {more, 1};
    // for (int i = 0; i <= more; i ++)

    // printf ("f[%d][%d] = %d\n", i, 0, f[i][0]),
    // printf ("f[%d][%d] = %d\n", i, 1, f[i][1]);
    for (int i = 0; i < 2; i ++) if (f[more][i] < f[state.first][state.second]) state = {more, i};
    dfs (state);

    for (int i = 0; i < len; i ++) putchar (ans[i]);
    puts ("");
}

int main (int t) {
    while (t --) work ();
    return 0;
}
}

namespace full1 {

void work () {

}

int main (int t) {
    while (t --) work ();
    return 0;
} 
}

int main (void) {

    freopen ("string.in", "r", stdin);
    freopen ("string.out", "w", stdout);

    for (int i = 1; i <= 200; i ++) bel[ i * (i + 1) >> 1 ] = i;

    int c, t; scanf ("%d%d", &c, &t);
    if (c <= 3) return bf :: main (t);
    if (c <= 6) return full0 :: main (t);
    if (c <= 9) return full1 :: main (t);

    return 0;
}

/*
勇敢的告别
勇敢地向过去和未来告别

-----
TBH, i loved u.
*/