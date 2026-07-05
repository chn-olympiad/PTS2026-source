#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long LL;

const int MAX_N = 260;

int n, m, a[MAX_N], b[MAX_N], xora[MAX_N], leri[MAX_N][MAX_N];

namespace try_1 {

    const int MAX_N = 18;

    bool ok;
    int x[MAX_N], la[MAX_N];

    bool check () {
        int now_n = n;
        for(int i = 1; i <= n; i ++) {
            la[i] = a[i];
        }
        for(int i = 1, val; i <= n-m; i ++) {
            if(x[i] == 1) {
                val = la[1] ^ la[2];
                for(int j = 1; j <= now_n-2; j ++) {
                    la[j] = la[j+2];
                }
                la[now_n-1] = val;
                -- now_n;
            }
            else {
                val = la[now_n] ^ la[now_n-1];
                for(int j = now_n-1; j >= 2; j --) {
                    la[j] = la[j-1];
                }
                la[1] = val;
                -- now_n;
            }
        }
        bool is = true;
        for(int i = 1; i <= m; i ++) {
            if(la[i] != b[i]) {
                is = false;
                break;
            }
        }
        return is;
    }

    void dfs (int u) {
        if(u == n-m+1) {
            ok = check();
            return;
        }
        if(ok) return;
        x[u] = 1;
        dfs(u+1);
        if(ok) return;
        x[u] = 2;
        dfs(u+1);
    }

    void run () {
        ok = false;
        dfs(1);
        if(ok) {
            printf("Yes\n");
            for(int i = 1; i <= n-m; i ++) {
                printf("%d ",x[i]);
            }
            printf("\n");
        }
        else {
            printf("No\n");
        }
    }
}

void out_fang (int o1, int o2) {
    if(o1 == 1 && o2 == 0) return;
    if(o1 == 0 && o2 == 1) return;
    if(o1 >= 2) {
        printf("1 ");
        out_fang(o1-2, o2+1);
    }
    else {
        printf("2 ");
        out_fang(o1+1, o2-2);
    }
}

namespace try_2 {

    void run () {
        bool ok = false;
        for(int i = 0; i <= n-1 && !ok; i ++) {
            for(int j = 0; i + j <= n-1 && !ok; j ++) {
                int xor2 = xora[i] ^ xora[n-j];
                int xor1 = xora[n] ^ xor2;
                if(leri[i][j] == 0) continue;
                if(leri[i][j] == 1 && leri[0][n-i-j] == 2) {
                    if(b[1] == xor1 && b[2] == xor2) {
                        ok = true;
                        printf("Yes\n");
                        out_fang(i, j);
                        out_fang(0, n-i-j);
                        printf("No\n");
                    }
                }
                if(leri[i][j] == 2 && leri[n-i-j][0] == 1) {
                    if(b[1] == xor2 && b[2] == xor1) {
                        printf("Yes\n");
                        out_fang(i, j);
                        out_fang(n-i-j, 0);
                        printf("\n");
                        ok = true;
                    }
                }
            }
        }
        if(!ok) printf("No\n");
    }
}

namespace try_3 {

    int fl[MAX_N], cnt;

    void run () {
        cnt = 0;
        bool ok = true;
        for(int i = 4, j = 4, x = 0, lst = 4; i <= n; i ++) {
            x ^= a[i];
            if(j < m && x == b[j] && leri[0][i-lst+1] == 2 && (j < m-1 || i == n)) {
                ++ cnt;
                fl[cnt] = i - lst + 1;
                ++ j;
                x = 0;
                lst = i+1;
            }
            if(i == n && j < m) ok = false;
        }
        if(ok) {
            printf("Yes\n");
            for(int i = cnt; i >= 1; i --) {
                out_fang(0, fl[i]);
            }
            printf("\n");
        }
        else {
            printf("No\n");
        }
    }
}

void run (int Case) {
    scanf("%d%d",&n,&m);
    xora[0] = 0;
    for(int i = 1; i <= n; i ++) {
        scanf("%d",&a[i]);
        xora[i] = xora[i-1] ^ a[i];
    }
    for(int i = 1; i <= m; i ++) {
        scanf("%d",&b[i]);
    }
    if(n == m) {
        bool ok_n_m = true;
        for(int i = 1; i <= n; i ++) {
            if(a[i] != b[i]) {
                ok_n_m = false;
                break;
            }
        }
        if(ok_n_m) printf("Yes\n\n");
        else printf("No\n");
        return;
    }
    if(m == 1) {
        int all = 0;
        for(int i = 1; i <= n; i ++) {
            all ^= a[i];
        }
        if(all == b[1]) {
            printf("Yes\n");
            for(int i = 1; i <= n-1; i ++) {
                printf("1 ");
            }
        }
        else printf("No\n");
        return;
    }
    if(Case == 1 || Case == 2) {
        try_1::run();
        return;
    }
    leri[0][0] = 0;
    leri[0][1] = 2;
    leri[1][0] = 1;
    for(int s = 2; s <= n; s ++) {
        for(int i = 0; i <= s; i ++) {
            if(i >= 2) leri[i][s-i] = leri[i-2][s-i+1];
            else if(s - i >= 2) leri[i][s-i] = leri[i+1][s-i-2];
            else leri[i][s-i] = 0;
        }
    }
    if(4 <= Case && Case <= 6) {
        try_2::run();
        return;
    }
    if(7 <= Case && Case <= 11) {
        try_3::run();
        return;
    }
    try_1::run();
    return;
}

int main () {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c, t;
    scanf("%d%d",&c,&t);
    while(t --) run(c);
    return 0;
}

/*
4 1
7 2
6 1 2 3 4 5 6
1 0
*/
