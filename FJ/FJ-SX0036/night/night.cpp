#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il int rd(){
    int s = 0, w = 1;
    char ch = getchar();
    for (; ch < '0' || ch > '9'; ch = getchar()) if (ch == '-') w = -1;
    for (; ch >= '0' && ch <= '9'; ch = getchar()) s = ((s << 1) + (s << 3) + ch - 48);
    return s * w;
}
const int N = 255, INF = 1e9;
int cid, T, n, m, a[N], b[N], tmp[N];
signed Main(){
    n = rd(), m = rd();
    for (int i = 1; i <= n; i++) a[i] = rd();
    for (int i = 1; i <= m; i++) b[i] = rd();
    if (cid == 3){
        for (int i = 1; i <= n; i++) b[1] ^= a[i];
        if (b[1]) return puts("No"), 0;
        puts("Yes");
        for (int i = 1; i < n; i++) printf ("1 ");
        return puts(""), 0;
    } else if (cid <= 2){
        int L = n - m;
        for (int S = 0; S < (1 << L); S++){
            list <int> lst; lst.clear();
            for (int i = 1; i <= n; i++) lst.push_back(a[i]);
            for (int i = 0, x, y; i < L; i++){
                if ((S >> i) & 1) x = lst.back(), lst.pop_back(), y = lst.back(), lst.pop_back(), lst.push_front(x ^ y);
                else x = lst.front(), lst.pop_front(), y = lst.front(), lst.pop_front(), lst.push_back(x ^ y);
            }
            int flg = 1;
            for (int i = 1; i <= m; i++, lst.pop_front()) if (lst.front() != b[i]) flg = 0;
            if (flg){
                puts("Yes");
                for (int i = 0; i < L; i++) printf ("%d ", ((S >> i) & 1) + 1);
                return puts(""), 0;
            }
        }
        return puts("No"), 0;
    }
    return 0;
}
signed main(){
    freopen ("night.in", "r", stdin);
    freopen ("night.out", "w", stdout);
    for (cid = rd(), T = rd(); T--;) Main();
    return 0;
}
/*
g++ night.cpp -o night -O2 -std=c++14
*/