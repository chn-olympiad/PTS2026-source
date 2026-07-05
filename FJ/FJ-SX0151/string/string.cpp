#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> PII;
typedef pair<int, PII> PIII;
const int N = 210, M = 2010, INF = 0x3f3f3f3f;

int n, K;
char s[N], a[N];
bool flag;
int f[2][M][M];
PIII pre[2][M][M];

bool check(int m)
{
    bool flag = false;
    for (int i = 1; i + n - 1 <= m; i ++ )
    {
        bool ok = true;
        for (int t1 = i, t2 = 1; t2 <= n; t1 ++ , t2 ++ ) ok &= (a[t1] == s[t2]);
        flag |= ok;
    }
    if (!flag) return false;
    int cnt = 0;
    for (int i = 1; i <= m; i ++ )
        for (int j = i; j <= m; j ++ )
        {
            int ok = 0;
            for (int t1 = 1, t2 = i; t1 <= n && t2 <= j; t1 ++ , t2 ++ )
            {
                if (s[t1] < a[t2]) {ok = -1; break;}
                else if (s[t1] > a[t2]) {ok = 1; break;}
            }
            if (!ok)
            {
                if (n < j - i + 1) ok = -1;
                else if (n > j - i + 1) ok = 1;
            }
            if (ok == 1) cnt ++ ;
        }
    return cnt == K;
}

void dfs(int x, int n)
{
    if (flag) return;
    if (x > n)
    {
        if (check(n))
        {
            for (int i = 1; i <= n; i ++ ) putchar(a[i]); putchar('\n');
            flag = true;
        }
        return;
    }
    a[x] = '0'; dfs(x + 1, n);
    if (flag) return;
    a[x] = '1'; dfs(x + 1, n);
}

void solve(int c)
{
    scanf("%d%d%s", &n, &K, s + 1);
    if (c <= 3)
    {
        flag = false;
        for (int i = n; i <= 15; i ++ )
        {
            dfs(1, i);
            if (flag) break;
        }
        if (!flag) printf("Impossible\n");
        return;
    }
    if (4 <= c && c <= 6)
    {
        if (n == 1) {printf("Impossible\n"); return;}
        memset(f, 0x3f, sizeof f); f[0][2001][0] = 0;
        for (int i = 2000; i; i -- )
        {
            int t;
            if (i < n) t = i * (i + 1) / 2;
            else t = (i * 2 - n + 2) * (n - 1) / 2;
            for (int op = 0; op < 2; op ++ )
                for (int j = 0; j <= K; j ++ )
                {
                    if (f[op][i][j] > f[op][i + 1][j]) f[op][i][j] = f[op][i + 1][j], pre[op][i][j] = {op, {i + 1, j}};
                    if (j >= t && f[op | (i >= n)][i][j] > f[op][i][j - t] + i + 1) f[op | (i >= n)][i][j] = f[op][i][j - t] + i + 1, pre[op | (j >= n)][i][j] = {op, {i, j - t}};
                }
        }
        if (f[1][1][K] == INF) {printf("Impossible\n"); return;}
        int op = 1, x = 1, y = K; bool flag = false;
        while (x <= 2000)
        {
            int t;
            if (x < n) t = x * (x + 1) / 2;
            else t = (x * 2 - n + 2) * (n - 1) / 2;
            int now = y - pre[op][x][y].second.second, cnt = now / t;
            while (cnt -- )
            {
                if (flag) putchar('1'); flag = true;
                for (int i = 1; i <= x; i ++ ) putchar('0');
            }
            PIII tmp = pre[op][x][y]; op = tmp.first, x = tmp.second.first, y = tmp.second.second;
        }
        putchar('\n');
        return;
    }
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, T; scanf("%d%d", &c, &T);
    while (T -- ) solve(c);
    return 0;
}