#include <bits/stdc++.h>

using namespace std;

typedef long long lnt;

const int N = 257;

int Tid;

int n, m;
int a[N];
int b[N];

namespace u1 {
    int l;
    int al;
    
    void solve() {
        l = n - m;
        al = 1 << l;
        for (int S = 0; S < al; ++ S) {
            deque<int> c(a + 1, a + n + 1);
            for (int i = 0; i < l; ++ i) {
                if (S >> i & 1) {
                    int x = c.back();
                    c.pop_back();
                    x ^= c.back();
                    c.pop_back();
                    c.push_front(x);
                } else {
                    int x = c.front();
                    c.pop_front();
                    x ^= c.front();
                    c.pop_front();
                    c.push_back(x);
                }
            }
            int fl = 1;
            for (int i = 1; i <= m; ++ i) {
                if (c[i - 1] != b[i]) {
                    fl = 0;
                    break;
                }
            }
            if (fl) {
                cout << "Yes\n";
                for (int i = 0; i < l; ++ i) {
                    cout << 1 + (S >> i & 1) << ' ';
                }
                cout << '\n';
                return;
            }
        }
        cout << "No\n";
    }
}

namespace u2 {
    void solve() {
        int x = 0;
        for (int i = 1; i <= n; ++ i) {
            x ^= a[i];
        }
        if (x == b[1]) {
            cout << "Yes\n";
            for (int i = 1; i < n; ++ i) {
                cout << "1 ";
            }
            cout << '\n';
        } else {
            cout << "No\n";
        }
    }
}

namespace u3 {
    void solve() {
        int l = 1;
        while (l <= m && a[l] == b[l]) {
            ++ l;
        }
        vector<int> ans;
        deque<int> c(a + 1, a + n + 1);
        auto push2 = [&]() {
            int x = c.back();
            c.pop_back();
            x ^= c.back();
            c.pop_back();
            c.push_front(x);
            ans.emplace_back(2);
            //cerr << "2\n";
            //for (auto i : c) {
            //    cerr << i << ' ';
            //}
            //cerr << '\n';
            return x;
        };
        auto push1 = [&]() {
            int x = c.front();
            c.pop_front();
            x ^= c.front();
            c.pop_front();
            c.push_back(x);
            ans.emplace_back(1);
            //cerr << "1\n";
            //for (auto i : c) {
            //    cerr << i << ' ';
            //}
            //cerr << '\n';
            return x;
        };
        
        int i = n, j = 0;
        while (i > l) {
            push2();
            i -= 2;
            ++ j;
        }
        if (i == l) {
            if (j < 2) {
                cout << "No\n";
                return;
            }
            push1();
            j -= 2;
            push2();
            ++ j;
            -- i;
        }
        while (i < m) {
            if (j < 2) {
                cout << "No\n";
                return;
            }
            int x = push1();
            j -= 2;
            if (x == b[i + 1]) {
                ++ i;
            } else {
                if (j < 2) {
                    cout << "No\n";
                    return;
                }
                push1();
                j -= 2;
                push2();
                ++ j;
            }
        }
        if (j % 3) {
            cout << "No\n";
            return;
        }
        while (j > 0) {
            push1();
            j -= 2;
            push2();
            ++ j;
            push1();
            j -= 2;
        }
        int fl = 1;
        assert((int) c.size() == m);
        assert(i == m);
        assert(j == 0);
        for (int i = 1; i <= m; ++ i) {
            if (c[i - 1] != b[i]) {
                fl = 0;
                break;
            }
        }
        if (fl) {
            cout << "Yes\n";
            for (int i = 0; i < l; ++ i) {
                cout << ans[i] << ' ';
            }
            cout << '\n';
        } else {
            cout << "No\n";
        }
    }
}

void INIT() { }

void WORK() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++ i) {
        cin >> a[i];
    }
    for (int i = 1; i <= m; ++ i) {
        cin >> b[i];
    }
    if (Tid <= 2) {
        u1::solve();
        return;
    }
    if (Tid == 3) {
        u2::solve();
        return;
    }
    if (7 <= Tid && Tid <= 11) {
        u3::solve();
        return;
    }
}

#define filename "night"

int main() {
    #ifdef filename
    freopen(filename ".in", "r", stdin);
    freopen(filename ".out", "w", stdout);
    #endif
    cin.tie(0)->sync_with_stdio(0);
    
    int Turn = 1;
    cin >> Tid;
    cin >> Turn;
    INIT();
    while (Turn -- ) {
        WORK();
    }
    return 0;
}
/*

7 1
50 10
1 1 1 432889372 1029478466 632869600 541956652 336831632 427521570 307706174 124647742 649141346 983539154 148199248 255838722 183260638 832055948 312007796 335820266 544279016 884554592 965797904 744766718 548194710 1041162794 714948124 886948446 203172708 686143856 327067490 714013014 169959744 350075948 252218338 21988942 969156324 655193254 296781110 392537850 757965466 1029030166 559090786 153778072 919060148 753666836 438959610 212259994 414305012 243545624 80725322
1 1 1 528973890 345613222 366609522 388541792 367224564 642697492 393532158

*/