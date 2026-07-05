#include <bits/stdc++.h>
#define filename "night"
using namespace std;

#define inf 0x3f3f3f3f
#define Linf 0x3f3f3f3f3f3f3f3fll
#define upw(i, a, b) for(int i = (a); i <= (b); ++i)
#define dnw(i, a, b) for(int i = (a); i >= (b); --i)
#define pii pair<int, int>
#define all(v) v.begin(), v.end()

template<class T> bool vmin(T &a, T b) { return b < a ? (a = b, 1) : 0; }
template<class T> bool vmax(T &a, T b) { return b > a ? (a = b, 1) : 0; }
template<class T> void clear(T &a) { T().swap(a); }

int n, m;
int Type;

void WaterM() {
    cin >> n >> m;
    vector<int> a(n), b(m);
    for(auto  &v : a) cin >> v;
    for(auto  &v : b) cin >> v;
    if(n == m) {
            if(a == b) return puts("Yes\n"), void();
        else return puts("No"), void();
    }
    upw(mask, 0, (1 << (n - m)) - 1) {
        vector<int> aa = a, bb = b;
        upw(i, 0, n - m - 1) {
            if(!(mask & (1 << i))) {
                int x = aa[0], y = aa[1];
                aa.erase(aa.begin());
                aa.erase(aa.begin());
                aa.push_back(x ^ y);
            }
            else {
                int x = aa.back(); aa.pop_back();
                int y = aa.back(); aa.pop_back();
                aa.insert(aa.begin(), x ^ y);
            }
        }
        if(aa == bb) {
                puts("Yes");
            upw(i, 0, n - m - 1) {
                if(mask & (1 << i)) cout << 2;
                else cout << 1;
                cout << ' ';
            }
            cout << '\n';
            return;
        }
    }
    puts("No");
}

signed main() {
    freopen(filename".in", "r", stdin), freopen(filename".out", "w", stdout);
    signed _ = 1;
    cin >> Type;
    scanf("%d", &_);
    upw(round, 1, _) WaterM();
    return 0;
}
