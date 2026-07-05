#include "perm.h"
#include <bits/stdc++.h>
#define loop(i, a, b) for(int i = (a) ; i <= (b) ; i++)
#define rloop(i, a, b) for(int i = (a) ; i >= (b) ; i--)
#define chkmax(a, b) (a = max(a, b))
#define chkmin(a, b) (b = min(a, b))
#define mid (((l) + (r)) >> 1)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int N = 3e4 + 5;
int id;
void init(int c, int t) {
    id = c;
    return;
}
vector<int> perm1(int n) {
    vector<int> a(n, -1), fa(n + 1);
    loop(i, 0, n) fa[i] = i;
    function<int(int)> find = [&](int x) {
        return fa[x] == x ? x : find(fa[x]);
    };
    int l = -1, r = n, x;
    while(l + 1 < r) {
        if(query(0, mid) == 0) l = mid;
        else r = mid;
    }
    int pl = r, pr = r;
    a[r] = 0, fa[r] = r + 1;
    int now = 1;
    while(true) {
        // cout << pl << ' ' << pr << ' ' << now << '\n';
        if(now == n) break;
        l = -1, r = pl;
        while(l + 1 < r) {
            if(x = (query(mid, pr)) == now) r = mid;
            else l = mid;
        }
        if(l >= 0) {
            x = query(l, pr);
            a[l] = now, pl = l, fa[l] = l + 1;
            loop(i, now + 1, x - 1) {
                int p = find(pl);
                a[p] = i, fa[p] = p + 1;
            }
            now = x;
            continue;
        }
        l = pr, r = n;
        while(l + 1 < r) {
            if((x = query(pl, mid)) == now) l = mid;
            else r = mid;
        }
        x = query(pl, r);
        a[r] = now, pr = r, fa[r] = r + 1;
        loop(i, now + 1, x - 1) {
            int p = find(pl);
            a[p] = i, fa[p] = p + 1;
        }
        now = x;
    }
    return a;
}
vector<int> perm2(int n) {
    vector<int> a(n, -1), q(n);
    loop(i, 0, n - 1) q[i] = query(0, i);
    int p = 0;
    a[p] = 0;
    int now = 1;
    while(true) {
        if(p == n) break;
        int l = p, r = n;
        while(l + 1 < r) {
            if(q[mid] == now) l = mid;
            else r = mid;
        }
        int x = q[r];
        a[r] = now, p = r;
        loop(i, now + 1, x - 1) {
            loop(j, 0, p) {
                if(a[j] == -1) {
                    a[j] = i;
                    break;
                }
            }
        }
        now = x;
    }
    return a;
}
vector<int> perm3(int n) {
    vector<int> a(n, -1), q(n);
    int p, pl, pr, l = -1, r = n;
    while(l + 1 < r) {
        if(query(0, mid) == 0) l = mid;
        else r = mid;
    }
    a[r] = 0, p = pl = pr = r;
    // cout << p << '\n';
    int now = 1;
    while(true) {
        if(now == n) break;
        if(pl == 0) {
            a[++pr] = now;
        } else if(pr == n - 1) {
            a[--pl] = now;
        } else {
            if(query(pl - 1, pr) > now) a[--pl] = now;
            else a[++pr] = now;
        }
        now++;
    }
    // loop(i, 0, n - 1) cout << a[i] << " \n"[i == n - 1];
    return a;
}
vector<int> perm(int n) {
    if(id <= 8) return perm1(n);
    else if(id <= 10) return perm2(
    vector<int> a(n, -1), q(n);
    loop(i, 0, n - 1) q[i] = query(0, i);
    int p = 0;n);
    else if(id <= 12) return perm3(n);
    return perm1(n);
}
