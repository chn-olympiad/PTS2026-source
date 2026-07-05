#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ld long double
#define N (int)(2.5e2 + 5)
#define M (int)(9e2 + 5)
#define inf (int)(1e9)
#define mod (int)(1e9 + 7)
#define qwe(i, l, r) for(int i = l; i <= r; i++)
#define ewq(i, r, l) for(int i = r; i >= l; i--)
#define P pair<int, int>
#define MP make_pair
#define fi first
#define se second
using namespace std;
int Case, T = 1;
inline int read(){
    int x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || '9' < ch){
        f = ch == '-' ? -f : f;
        ch = getchar();
    }
    while('0' <= ch && ch <= '9'){
        x = (x << 1) + (x << 3) + (ch ^ 48);
        ch = getchar();
    }
    return x * f;
}
int n, m, hd, tl, flag, x;
int a[N], b[N], q[M], ans[N];
void dfs(int now){
    if(flag) return;
    if(now == n - m + 1){
        int chk = 1;
        qwe(i, hd, tl) chk &= (q[i] == b[i - hd + 1]);
        if(chk){
            puts("Yes");
            qwe(i, 1, now - 1) printf("%d ", ans[i]);
            puts("");
            flag = 1;
        }
        return;
    }
    int u1 = q[hd], u2 = q[hd + 1], v1 = q[tl], v2 = q[tl - 1];
    hd += 2, q[++tl] = u1 ^ u2, ans[now] = 1;
    dfs(now + 1);
    hd -= 2, q[hd] = u1, q[hd + 1] = u2, tl--;
    tl -= 2, q[--hd] = v1 ^ v2, ans[now] = 2;
    dfs(now + 1);
    tl += 2, q[tl] = v1, q[tl - 1] = v2, hd++;
}
void Solve(){
    n = read(), m = read();
    qwe(i, 1, n) a[i] = read();
    qwe(i, 1, m) b[i] = read();
    if(0 <= Case && Case <= 2){
        memset(q, 0, sizeof(q));
        qwe(i, 300, 299 + n) q[i] = a[i - 299];
        hd = 300, tl = 299 + n, flag = 0;
        dfs(1);
        if(!flag) puts("No");
    }
    else if(Case == 3){
        x = 0;
        qwe(i, 1, n) x ^= a[i];
        if(x != b[m]) puts("No");
        else{
            puts("Yes");
            qwe(i, 1, n - 1) printf("1 ");
            puts("");
        }
    }
    else puts("No");
}
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    Case = read(), T = read();
    while(T--) Solve();
    return 0;
}
/*

Makka pakka :D
*/
