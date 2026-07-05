#include <bits/stdc++.h>
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
using namespace std;

int T, tid;

namespace sub_16 {
    const int N = 20;
    int n, m;
    bool flag;
    deque<int> A, B;
    vector<int> ans;

    void dfs(int x) {
        if(flag) return;
        if(x == m) {
            if(A == B) {
                flag = 1;
                puts("Yes");
                for(int x : ans) printf("%d ", x);
                putchar('\n');
            }
            return;
        }
        int a = A[0], b = A[1];
        ans.push_back(1), A.pop_front(), A.pop_front(), A.push_back(a ^ b);
        dfs(x - 1);
        ans.pop_back(), A.push_front(b), A.push_front(a), A.pop_back();

        a = A[x - 1], b = A[x - 2];
        ans.push_back(2), A.pop_back(), A.pop_back(), A.push_front(a ^ b);
        dfs(x - 1);
        ans.pop_back(), A.push_back(b), A.push_back(a), A.pop_front();
    }
    
    void work() {
        flag = 0;
        scanf("%d%d", &n, &m);
        A.resize(n), B.resize(m);
        for(int i = 0; i < n; i++) scanf("%d", &A[i]);
        for(int i = 0; i < m; i++) scanf("%d", &B[i]);
        dfs(n);
        if(!flag) puts("No");
    }
    void MAIN() {while(T--) work();}
}

namespace M1 {
    void work() {
        int n, m, sum = 0; scanf("%d%d", &n, &m);
        for(int i = 1; i <= n; i++) {
            int a; scanf("%d", &a);
            sum ^= a;
        }
        int a; scanf("%d", &a);
        if(a == sum) {
            puts("Yes");
            for(int i = 1; i < n; i++) printf("%d ", 1);
            putchar('\n');
        } else puts("No");
    }
    void MAIN() {while(T--) work();}
}

namespace sub_B {
    const int N = 300;
    int n, m;
    int A[N], B[N];
    deque<int> ans;

    void work() {
        ans.clear();
        bool flag = 0;
        scanf("%d%d", &n, &m);
        for(int i = 1; i <= n; i++) scanf("%d", &A[i]);
        for(int i = 1; i <= m; i++) scanf("%d", &B[i]);
        bool prech = 0;
        for(int l = 4, r = 4; l <= n && r <= m; r++) {
            int sum = A[l], cnt = 1; l++;
            while(l <= n && sum != B[r]) sum ^= A[l], l++, cnt++;
            if(cnt % 3 != 1 || sum != B[r] || (cnt == 1 && prech)) {puts("No"); return;}
            if(cnt > 1) prech = 1;
            ans.push_front(2), ans.push_front(2), cnt -= 2;
            while(cnt > 2) ans.push_front(1), ans.push_front(2), ans.push_front(2), cnt -= 3;
        }
        int need = m - 3;
        for(int i = 1; i <= need; i++) ans.push_back(1);
        puts("Yes");
        for(int x : ans) printf("%d ", x);
        putchar('\n');
    }
    void MAIN() {while(T--) work();}
}

int main() {
    FILE("night");
    scanf("%d%d", &tid, &T);
    if(tid <= 2) sub_16::MAIN();
    else if(tid == 3) M1::MAIN();
    else if(tid >= 7 && tid <= 11) sub_B::MAIN();
    return 0;
}