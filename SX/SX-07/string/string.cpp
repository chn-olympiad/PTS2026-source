#include<bits/stdc++.h>
using namespace std;
inline int read() {
    int x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || ch > '9') {
        if(ch == '-')   f = -1;
        ch = getchar();
    }
    while(ch >= '0' && ch <= '9') {
        x = (x << 3) + (x << 1) + ch - '0';
        ch = getchar();
    }
    return x * f;
}
int Tesc, n, k;
namespace Sub1 {
    char s[1005], t[1005];
    int m;
    bool isans;
    bool check() {
        bool issub = false;
        for(int i = 1; i <= m - n + 1; ++i) {
            bool flag = true;
            for(int j = i; j <= i + n - 1; ++j) {
                if(t[j] != s[j - i + 1]) {
                    flag = false;
                    break;
                }
            }
            if(flag) {
                issub = true;
                break;
            }
        }
        if(!issub)  return false;
        int tmp = 0;
        for(int i = 1; i <= m; ++i) {
            for(int j = 1; j <= min(m - i + 1, n); ++j) {
                if(s[j] > t[i + j - 1]) {
                    tmp += m - (i + j - 1) + 1;
                    break;
                }
                if(s[j] < t[i + j - 1]) {
                    break;
                }
                if(j < n)   ++tmp;
            }
        }
        if(tmp == k)    return true;
        return false;
    }
    void dfs(int step) {
        if(step == m + 1) {
            if(check()) {
                isans = true;
            }
            return;
        }
        t[step] = '0';
        dfs(step + 1);
        if(isans)   return;
        t[step] = '1';
        dfs(step + 1);
        return;
    }
    void work() {
        for(int i = 1; i <= n; ++i) {
            cin>>s[i];
        }
        for(int i = n; i <= 15; ++i) {
            isans = false;
            m = i;
            dfs(1);
            if(isans) {
                for(int j = 1; j <= m; ++j) {
                    cout<<t[j];
                }
                cout<<endl;
                return;
            }
        }
        printf("Impossible\n");
        return;
    }
}
namespace Sub2 {
    char s[1005];
    int pre[2005][2005], g[2005];
    bool f[2005][2005];
    void pt(int id, int x) {
        if(id == 0) return;
        int pr = pre[id][x];
        int nxt = x - g[id - pr - 1];
        pt(pr, nxt);
        if(pr) {
            cout<<'1';
            for(int i = 1; i <= id - pr - 1; ++i) {
                cout<<'0';
            }
        }
        else {
            for(int i = 1; i <= id - pr; ++i) {
                cout<<'0';
            }
        }
        return;
    }
    void work() {
        for(int i = 1; i <= n; ++i) {
            cin>>s[i];
        }
        g[0] = 0;
        for(int i = 1; i <= n - 1; ++i) {
            g[i] = g[i - 1] + i;
        }
        if(n == 1 && k != 0) {
            printf("Impossible\n");
            return;
        }
        if(n == 1 && k == 0) {
            printf("0\n");
            return;
        }
        if((n + 2) * (n - 1) / 2 > k) {
            printf("Impossible\n");
            return;
        }
        for(int i = 0; i <= k; ++i) {
            for(int j = 0; j <= k; ++j) {
                f[i][j] = false;
                pre[i][j] = 0;
            }
        }
        for(int i = n; i <= k; ++i) {
            int res = (2 * i - n + 2) * (n - 1) / 2;
            if(res > k) break;
            if(res == k) {
                for(int j = 1; j <= i; ++j) {
                    cout<<'0';
                }
                printf("\n");
                return;
            }
            f[i][res] = true;
            pre[i][res] = 0;
        }
        for(int i = n; i <= k; ++i) {
            for(int j = 0; j <= k; ++j) {
                if(!f[i][j])    continue;
                for(int len = 1; len < n; ++len) {
                    if(j + g[len] > k)  break;
                    f[i + len + 1][j + g[len]] = true;
                    pre[i + len + 1][j + g[len]] = i;
                }
            }
            if(f[i][k]) {
                pt(i, k);
                printf("\n");
                break;
            }
        }
        return;
    }
}
void work() {
    n = read(); k = read();
    if(Tesc <= 3) {
        Sub1::work();
    }
    else {
        Sub2::work();
    }
    return;
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    Tesc = read();int T = read();
    while(T--) {
        work();
    }
    return 0;
}
//recollector