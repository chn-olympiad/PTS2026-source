#include <bits/stdc++.h>
#define loop(i, a, b) for(int i = (a) ; i <= (b) ; i++)
#define rloop(i, a, b) for(int i = (a) ; i >= (b) ; i--)
#define chkmax(a, b) (a = max(a, b))
#define chkmin(a, b) (a = min(a, b))
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int N = 2e2 + 5;
int n, k, f;
char s[N], t[N];
void find(int len) {
    loop(sta, 0, (1 << len) - 1) {
        loop(j, 1, len) t[j] = 48 ^ ((sta >> (j - 1)) & 1);
        bool exs = 0;
        loop(i, 1, len - n + 1) {
            bool same = 1;
            loop(j, 1, n) {
                if(s[j] != t[j + i - 1]) {
                    same = 0;
                    break;
                }
            }
            if(same) {
                exs = 1;
                break;
            }
        }
        if(!exs) continue;
        int cnt = 0;
        loop(i, 1, len) {
            loop(j, 1, min(len - i + 1, n)) {
                if(t[i + j - 1] > s[j]) {
                    break;
                } else if(t[i + j - 1] < s[j]) {
                    cnt += len - i - j + 2;
                    break;
                }
                if(j == n) break;
                cnt++;
                if(cnt > k) break;
            }
            if(cnt > k) break;
        }
        if(cnt == k) {
            f = 1;
            return ;
        }
    }
}
void subtask1() {
    f = 0;
    loop(len, n, 15) {
        find(len);
        if(f) {
            t[len + 1] = 0;
            cout << (t + 1) << '\n';
            return ;
        }
    }
    cout << "Impossible" << '\n';
}
void subtask2() {
    k -= ((n * (n + 1) / 2) - 1);
    if(k < 0) {
        cout << "Impossible" << '\n';
        return ;
    }
    int x = k / (n - 1), xans, minlen = INT_MAX;
    loop(num1, 0, x) {
        // cout << num1 << endl;
        int len = num1, now = k - num1 * (n - 1);
        rloop(i, n - 1, 1) {
            int xx = (i + 1) * i / 2;
            while(now >= xx) {
                len += i + 1, now -= xx;
            }
        }
        if(len < minlen) {
            minlen = len, xans = num1;
        }
        // cout << num1 << endl;
    }
    x = xans;
    loop(i, 1, n + x) cout << '0';
    k -= x * (n - 1);
    rloop(i, n - 1, 1) {
        int xx = (i + 1) * i / 2;
        while(k >= xx) {
            k -= xx;
            cout << '1';
            loop(j, 1, i) cout << '0';
        }
    }
    cout << '\n';
}
void solve(int id) {
    cin >> n >> k >> (s + 1);
    if(id <= 3) subtask1();
    else subtask2();
}
signed main() {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, t; cin >> c >> t; while(t--)
    solve(c);
    return 0;
}