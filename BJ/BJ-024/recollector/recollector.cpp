

#include <cstdio>
#include <vector>
#include <ctime>

using namespace std;

const int P = 998244353;
int C, T;
int N;
int inv[5009];
vector<int> E[5009];
int f[5009][5009];
int S[5009];
int g[5009], ts[5009];
int mx[5009], siz[5009];
int Pow (int a, int b) {
    int ans = 1;
    while (b) {
        if (b & 1) ans = (1ll * ans * a) % P;
        a = (1ll * a * a) % P;
        b >>= 1;
    }
    return ans;
}
int res;
void Dfs (int x, int p) {
    int ss = 0; mx[x] = 1, siz[x] = 1;
    for (int v : E[x])
        if (v != p) Dfs(v, x), siz[x] += siz[v], ss += mx[v], mx[x] = max(mx[x], mx[v] + 1);
    for (int i = 0; i <= ss; i++) S[i] = 0;
    S[0] = 1;
    if (mx[x] == 1) {
        f[x][1] = 1;
        return;
    }
    int s = 0, t;
    for (int v : E[x])
        if (v != p) {
            for (int i = 0; i <= s; i++)
                for (int j = 0; j <= mx[v]; j++)
                    if (f[v][j]) ts[i + j] = (ts[i + j] + 1ll * S[i] * f[v][j]) % P;
            s += mx[v];
            for (int i = 0; i <= s; i++) S[i] = ts[i], ts[i] = 0;
        }
    int iv;
    for (int v : E[x])
        if (v != p) {
            for (int j = 0; j <= s; j++) ts[j] = S[j];
            iv = Pow(f[v][mx[v]], P - 2);
            for (int i = s - mx[v]; i >= 0; i--) {
                g[i] = (1ll * ts[i + mx[v]] * iv) % P;
                for (int j = 0; j <= mx[v]; j++) ts[j + i] = (ts[j + i] - 1ll * g[i] * f[v][j]) % P;
            }
            for (int i = 1; i <= mx[v]; i++) {
                t = 0;
                for (int j = 0; j <= s - mx[v]; j++) {
                    t = (t + 1ll * ((1ll * i * inv[i + j]) % P) * ((1ll * f[v][i] * g[j]) % P)) % P;
                }
                res = (res + 1ll * t * (siz[x] - 1 - siz[v])) % P;
                f[x][i + 1] = (f[x][i + 1] + t) % P;
            }
        }
}

int main () {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    inv[0] = 1;
    for (int i = 1; i <= 5000; i++) inv[i] = Pow(i, P - 2);
    scanf("%d%d", &C, &T);
    int a, b;
    while (T--) {
        for (int i = 1; i <= N; i++) {
            E[i].clear();
            for (int j = 0; j <= mx[i]; j++) f[i][j] = 0;
        }
        scanf("%d", &N);
        for (int i = 1; i < N; i++) scanf("%d%d", &a, &b), E[a].push_back(b), E[b].push_back(a);
        res = 0;
        Dfs(1, 0);
        printf("%d\n", (res + P) % P);
    }
    return 0;
}