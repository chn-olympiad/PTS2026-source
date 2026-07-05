#include<bits/stdc++.h>
using namespace std;
#define I inline
#define gc getchar
#define pc putchar
#define ll long long
I int read() {
    int x = 0; char ch = gc();
    while(ch < '0' || ch > '9') ch = gc();
    while(ch >= '0' && ch <= '9') x = x * 10 + (ch ^ 48), ch = gc();
    return x;
}
I void write(int x) {
    if(x < 0) pc('-'), x = -x;
    char s[15]; int tot = 0;
    if(x == 0) {pc('0'); return ;}
    while(x) {
        s[tot++] = x % 10 + '0';
        x /= 10;
    }
    while(tot--) pc(s[tot]);
}
const int N = 310;
int a[N], n, m, b[N];
deque<int> q; bool ok;
int op[N];
void dfs(int step) {
    if(ok) return ;
    if(step == n - m) {
        bool flag = 0;
        for(int i = 1; i <= m; i++) {
            if(q[i - 1] != b[i]) {
                flag = 1;
                break;
            }
        }
        if(!flag) {
            puts("Yes");
            for(int i = 0; i < step; i++) printf("%d ", op[i]);
            puts("");
            ok = 1; return ;
        }
        return ;
    }
    int a = q.back(); q.pop_back();
    int b = q.back(); q.pop_back();
    q.push_front(a ^ b); op[step] = 2;
    dfs(step + 1);
    q.push_back(b); q.push_back(a);
    q.pop_front();
    a = q.front(); q.pop_front();
    b = q.front(); q.pop_front();
    q.push_back(a ^ b); op[step] = 1;
    dfs(step + 1);
    q.push_front(b); q.push_front(a);
    q.pop_back();
    op[step] = 0;
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c = read(), t = read();
    while(t--) {
        n = read(), m = read();
        int sum1 = 0, sum2 = 0;
        for(int i = 1; i <= n; i++) a[i] = read(), sum1 ^= a[i];
        for(int i = 1; i <= m; i++) b[i] = read(), sum2 ^= b[i];
        if(sum1 != sum2) {puts("No"); continue;}
        if(m == 1) {
            puts("Yes");
            for(int i = 1; i < n; i++) printf("1 ");
            puts("");
            continue;
        }
        if(n == m) {
            bool flag = 0;
            for(int i = 1; i <= n; i++) if(a[i] != b[i]) {flag = 1; break;}
            if(flag) puts("No");
            else {
                puts("Yes\n");
            }
            continue;
        }
        if(c <= 2) {
            while(!q.empty()) q.pop_back();
            for(int i = 1; i <= n; i++) q.push_back(a[i]);
            ok = 0; dfs(0);
            if(!ok) puts("No");
        }
        else {
            puts("Yes");
            for(int i = 1; i <= n - m; i++) printf("2 ");
            puts("");
        }
    }
    return 0;
}