#include<bits/stdc++.h>
#define mem(a, v) memset(a, v, sizeof(a))

using namespace std;

const int maxn = 200 + 10, maxk = 3000 + 10;

int c, t, n, k, tot;
char s[maxn], tmp[maxn], res[maxn];
int f[maxk], pre[maxk];

inline int cmp(int l, int r){
    for (int i = 1; i <= min(n, r - l + 1); i++){
        if (tmp[l + i - 1] < s[i]){
            return 1;
        }
        if (tmp[l + i - 1] > s[i]){
            return 0;
        }
    }
    return r - l + 1 < n ? 1 : r - l + 1 == n ? -1 : 0;
}

inline int calc(int x){
    return x < n ? x * (x + 1) >> 1 : ((x << 1) - n + 2) * (n - 1) >> 1;
}

int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d %d", &c, &t);
    while (t--){
        scanf("%d %d %s", &n, &k, s + 1);
        if (c >= 1 && c <= 3){
            res[1] = 0;
            for (int len = 15; len; len--){
                for (int sta = 0; sta < 1 << len; sta++){
                    for (int i = 1; i <= len; i++){
                        tmp[i] = (sta >> i - 1 & 1) + '0';
                    }
                    int cnt = 0;
                    bool fl = false;
                    for (int i = 1; i <= len; i++){
                        for (int j = i; j <= len; j++){
                            const int v = cmp(i, j);
                            if (v == 1){
                                cnt++;
                            }else if (v == -1){
                                fl = true;
                            }
                        }
                    }
                    if (cnt == k && fl){
                        for (int i = 1; i <= len; i++){
                            res[i] = tmp[i];
                        }
                        res[len + 1] = 0;
                    }
                }
            }
            printf("%s\n", res[1] ? res + 1 : "Impossible");
            continue;
        }
        if (c >= 4 && c <= 6){
            cerr << calc(334) << endl;
            int now = 1e9;
            for (int len = n; calc(len) <= k; len++){
                mem(f, 0x3f), f[0] = 0;
                for (int i = 1; i <= k; i++){
                    for (int j = 1; calc(j) <= i; j++){
                        f[i] > f[i - calc(j)] + j + 1 && (f[i] = f[i - calc(j)] + j + 1, pre[i] = i - calc(j));
                    }
                }
                if (len + f[k - calc(len)] < now){
                    now = len + f[k - calc(len)], tot = 0;
                    for (int i = 1; i <= len; i++){
                        res[++tot] = '0';
                    }
                    for (int x = k - calc(len); x; x = pre[x]){
                        const int p = f[x] - f[pre[x]] - 1;
                        res[++tot] = '1';
                        for (int i = 1; i <= p; i++){
                            res[++tot] = '0';
                        }
                    }
                    res[++tot] = 0;
                }
            }
            printf("%s\n", now == 1e9 ? "Impossible" : res + 1);
        }
    }

return 0;
}