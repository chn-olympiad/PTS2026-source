#include <bits/stdc++.h>
using namespace std;
const int N = 205, M = 3005;
namespace FORCE {

int n, m;
char s[N];
int a[N];
int ans[N];
bool cmp(int* s1, int l1, int* s2, int l2) {
    for (int i = 0; i < min(l1, l2); i++) {
        if (s1[i] < s2[i]) return true;
        if (s1[i] > s2[i]) return false;
    }
    if (l1 < l2) return true;
    return false;
}
void work() {
    scanf("%d%d", &n, &m);
    scanf("%s", s + 1);
    for (int i = 1; i <= n; i++) a[i] = s[i] - '0';
    for (int l = 1; l <= 15; l++) {
        for (int i = 0; i < (1 << l); i++) {
            for (int k = 0; k < l; k++) ans[k + 1] = (i >> k & 1);
            // if (l == 2 && ans[1] == 1 && ans[2] == 0)
            // puts("HERE");
            // if (l == 2) {
            //     puts("HERE");
            //     for (int i = 1; i <= l; i++) printf("%d ", ans[i]);
            //     puts("\n");
            // }
            int cnt = 0;
            bool fl=false;
            for (int L = 1; L + n - 1 <= l; L++) {
                bool ok =true;
                for (int j = 0; j < n; j++) if (a[j + 1] != ans[L + j]) {ok =false;break;}
                if(ok){fl = true;break;}
            }
            if(!fl)continue;
            for (int L = 1; L <= l; L++) {
                for (int R = L; R <= l; R++) {
                    if (cmp(ans + L, R - L + 1, a + 1, n)) cnt++;
                }
            }
            if (cnt == m) {
                for (int i = 1; i <= l; i++) printf("%d", ans[i]);
                puts("");
                return ;
            }
        }
    }
    puts("Impossible");
}
int t;
void solve() {
    scanf("%d", &t);
    while (t--) work();//, exit(0);
}
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int ct;
    scanf("%d", &ct);
    if (ct <= 3) FORCE::solve();
    return 0;
}