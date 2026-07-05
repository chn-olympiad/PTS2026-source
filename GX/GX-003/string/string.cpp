#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <bitset>
using namespace std;
typedef long long LL;

const char *NO_ = "Impossible";
const int _N = 200, MAX_N = _N+10;

int n, k, s[MAX_N];

namespace checker {
    bool is_less (int l1, int r1, int l2, int r2, int *g) {
        for(int i = 0; i <= min(r1-l1,r2-l2); i ++) {
            if(g[l1+i] < s[l2+i]) return true;
            if(g[l1+i] > s[l2+i]) return false;
        }
        return r1-l1 < r2-l2;
    }

    bool is_equ (int l1, int r1, int l2, int r2, int *g) {
        for(int i = 0; i <= min(r1-l1,r2-l2); i ++) {
            if(g[l1+i] < s[l2+i]) return false;
            if(g[l1+i] > s[l2+i]) return false;
        }
        return r1-l1 == r2-l2;
    }

    bool check (int l, int *g) {
        bool has = false;
        for(int i = 1; i <= l-n+1; i ++) {
            if(is_equ(i, i+n-1, 1, n, g)) {
                has = true;
                break;
            }
        }
        if(!has) return false;
        int op = 0;
        for(int i = 1; i <= l; i ++) {
            for(int j = i; j <= l; j ++) {
                if(is_less(i, j, 1, n, g)) {
                    ++ op;
                    if(op > k) return false;
                }
            }
        }
        return op == k;
    }
}

namespace try_1 {

    const int _N = 15, MAX_N = _N+3;

    int length, g[MAX_N];

    bool ok;

    void dfs (int u) {
        if(u == length+1) {
            ok = checker::check(length, g);
            return;
        }
        if(ok) return;
        g[u] = 0;
        dfs(u+1);
        if(ok) return;
        g[u] = 1;
        dfs(u+1);
    }

    void run () {
        ok = false;
        for(length = n; length <= _N; length ++) {
            ok = false;
            dfs(1);
            if(ok) break;
        }
        if(ok) {
            for(int i = 1; i <= length; i ++) {
                printf("%d",g[i]);
            }
            printf("\n");
        }
        else {
            printf("%s\n",NO_);
        }
    }
}

namespace try_2 {
    const int MAX_N = 55;

    int g[MAX_N*4];

    int gou_zao (int now, int di_yi) {
        int op = di_yi;
        for(int i = 1; i <= op; i ++) g[i] = 0;
        while(now < k) {
            g[++ op] = 1;
            int uy = 1;
            while(now + uy <= k) {
                ++ op;
                g[op] = 0;
                now += uy;
                if(uy < n-1) ++ uy;
            }
        }
        return op;
    }

    void run () {
        if(k < n*(n+1)/2-1) {
            printf("%s\n",NO_);
            return;
        }
        int mini = 1e9, qu_i = 0, it_j = 0;
        for(int i = n, j = n*(n+1)/2-1; j <= k; i ++, j += n-1) {
            int l = gou_zao(j, i);
            if(l < mini) {
                mini = l;
                qu_i = i;
                it_j = j;
                //printf("i = %d  j = %d  l = %d  hefa = %d\n",i,j,l,checker::check(l, g));
            }
        }
        gou_zao(it_j, qu_i);
        //printf("it_j = %d  qu_i = %d  mini = %d  hefa = %d\n",it_j,qu_i,mini,checker::check(mini, g));
        for(int i = 1; i <= mini; i ++) {
            printf("%d",g[i]);
        }
        printf("\n");
    }
}

namespace try_3 {

    const int MAX_N = 55, MAX_K = 2005;

    bitset<MAX_N> dp[MAX_N][MAX_K];
    int g[MAX_N][MAX_K];

    void work (int l) {

    }

    void run () {

    }
}

void run (int Case) {
    scanf("%d%d",&n,&k);
    for(int i = 1; i <= n; i ++) {
        char x = getchar();
        while(x != '0' && x != '1') x = getchar();
        s[i] = x - '0';
    }
    if(1 <= Case && Case <= 3) {
        try_1::run();
        return;
    }
    if(4 <= Case && Case <= 6) {
        try_2::run();
        return;
    }
    if(7 <= Case && Case <= 9) {
        try_3::run();
        return;
    }
    try_1::run();
}

int main () {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C, T;
    scanf("%d%d",&C,&T);
    while(T --) run(C);
    return 0;
}
