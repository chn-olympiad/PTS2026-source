#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
int c, t;
namespace A{
    const int N = 20, M = 4e4 + 5;
    int n, k, a[N], sum[N];
    char s[N];
    int cmp(int l, int r){
        int i = 1, j = l;
        for ( ; i <= n && j <= r; i++, j++){
            if (s[i] - '0' > a[j]){
                return -1;
            }
            if (s[i] - '0' < a[j]){
                return 1;
            }
        }
        if (i > n && j <= r){
            return 1;
        }
        if (j > r && i <= n){
            return -1;
        }
        return 0;
    }
    void solve(){
        while (t--){
            scanf("%d%d%s", &n, &k, s + 1);
            int sval = 0;
            for (int i = 1; i <= n; i++){
                if (s[i] == '1'){
                    sval |= (1 << (n - i));
                }
            }
            bool flag = false;
            for (int len = 1; len <= 15; len++){
                int lim = (1 << len) - 1;
                for (int sta = 0; sta <= lim; sta++){
                    for (int i = 1; i <= len; i++){
                        a[i] = ((sta >> (len - i)) & 1);
                    }
                    bool f = false;
                    int cnt = 0;
                    for (int i = 1; i <= len; i++){
                        for (int j = i; j <= len; j++){
                            int pos = cmp(i, j);
                            if (pos == 0){
                                f = true;
                            }
                            else if (pos == -1){
                                cnt++;
                            }
                        }
                    }
                    if (f && cnt == k){
                        flag = true;
                        for (int i = 1; i <= len; i++){
                            printf("%d", a[i]);
                        }
                        printf("\n");
                        goto end;
                    }
                }
            }
            end:
            if (!flag){
                printf("Impossible\n");
            }
        }
    }
}
namespace B{
    const int N = 55, M = 2e3 + 5;
    int n, k, c[M], f[M], pos[M];
    char s[N];
    void solve(){
        while (t--){
            scanf("%d%d%s", &n, &k, s + 1);
            for (int i = 0; i < M; i++){
                c[i] = -1;
            }
            for (int i = 1; i < M; i++){
                int val = 0;
                if (i < n){
                    val = i * (i + 1) / 2;
                }
                else{
                    val = n * (n - 1) / 2 + (i - n + 1) * (n - 1);
                }
                if (val >= M){
                    break;
                }
                c[val] = i + 1;
            }
            memset(f, 0x3f, sizeof(f));
            f[0] = 0;
            for (int i = 1; i < M; i++){
                if (c[i] == -1){
                    continue;
                }
                for (int j = M - 1; j >= i; j--){
                    f[j] = min(f[j], f[j - i] + c[i]);
                }
            }
            int cur = k, id = M - 1, m = 0;
            while (cur){
                if (c[id] != -1 && cur >= id && f[cur] == f[cur - id] + c[id]){
                    pos[++m] = id;
                    cur -= id;
                }
                id--;
            }
            if (c[pos[1]] - 1 < n){
                printf("Impossible\n");
                continue;
            }
            for (int i = 1; i < m; i++){
                for (int j = 1; j < c[pos[i]]; j++){
                    printf("0");
                }
                printf("1");
            }
            for (int j = 1; j < c[pos[m]]; j++){
                printf("0");
            }
            printf("\n");
        }
    }
}
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d%d", &c, &t);
    if (c >= 1 && c <= 3){
        A::solve();
    }
    else if (c >= 4 && c <= 6){
        B::solve();
    }
}