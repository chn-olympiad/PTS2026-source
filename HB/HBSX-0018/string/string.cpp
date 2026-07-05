#include <bits/stdc++.h>
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
using namespace std;

int T, tid;

namespace sub_15 {
    const int N = 20;

    char S[N], ans[N], tmp[N];
    int mi;
    int n, k;

    bool check(int len) {
        int cnt = 0;
        bool same = 0;
        for(int l = 1; l <= len; l++) {
            int dif = 0;
            for(int r = l; r <= len; r++) {
                if(dif == 0) {
                    if(r - l + 1 > n) dif = 1;
                    else if(S[r - l + 1] > tmp[r]) dif = -1;
                    else if(tmp[r] > S[r - l + 1]) dif = 1;
                }
                if(r - l + 1 == n && dif == 0) same = 1, cnt--;
                if(dif == 1) break;
                if(dif <= 0) cnt++;
            }
        }
        return (cnt == k) && same;
    }

    void dfs(int x) {
        if(check(x - 1) && x - 1 < mi) {
            mi = x - 1;
            for(int i = 1; i < x; i++) ans[i] = tmp[i];
        }
        if(x > 15) return;
        tmp[x] = '0', dfs(x + 1);
        tmp[x] = '1', dfs(x + 1);
    }

    void work() {
        scanf("%d%d", &n, &k);
        scanf("%s", S + 1);
        mi = 20;
        dfs(1);
        if(mi <= 15) printf("%s\n", ans + 1);
        else puts("Impossible");
    }
    void MAIN() {while(T--) work();}
}

namespace ALL0 {
    const int N = 2010;
    
    int n, k;
    char S[N];
    int f[N][N];
    pair<int, int> back[N][N];

    void print(int i, int j) {
        if(i == 0 && j == n) return;
        print(back[i][j].first, back[i][j].second);
        if(!j) putchar('1');
        else putchar('0');
    }

    void work() {
        scanf("%d%d", &n, &k);
        scanf("%s", S + 1);
        k -= (n + 2) * (n - 1) / 2;
        if(k < 0) {puts("Impossible"); return;}
        printf("%s", S + 1);
        memset(f, 63, sizeof f);
        f[0][n] = k;
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) if(f[i][j] == 0) {print(i, j); putchar('\n'); return;}
            for(int j = 0; j < N; j++) {
                if(f[i][j] > k) continue;
                int del = min(j + 1, n - 1);
                if(f[i][j] >= del && f[i + 1][j + 1] > f[i][j] - del) back[i + 1][j + 1] = {i, j}, f[i + 1][j + 1] = f[i][j] - del;
                if(f[i + 1][0] > f[i][j]) back[i + 1][0] = {i, j}, f[i + 1][0] = f[i][j];
            }
        }
    } 
    void MAIN() {while(T--) work();}
}

int main() {
    FILE("string");
    scanf("%d%d", &tid, &T);
    if(tid <= 3) sub_15::MAIN();
    else if(tid == 4 || tid == 5 || tid == 6) ALL0::MAIN();
    return 0;
}