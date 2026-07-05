#include <iostream>

using namespace std;

#define PII pair<int, int>
#define MP make_pair

const int N = 205;

int _C;
int n, k, f[5005];
char s[N];
PII from[5005];

bool check(int t, int len) {
    int flag = 0, cnt = 0;
    
    for(int l = len - 1; ~l; l--) {
        for(int r = l; ~r; r--) {
            if(((t >> r) & 1) == s[l - r] - '0') {
                // cout << "ok\n";
                if(l - r + 1 == n) {
                    flag = 1;
                    break;
                }
                cnt++;
            } else if(((t >> r) & 1) > s[l - r] - '0') {
                break;
            } else {
                cnt += r + 1;
                break;
            }

            // cout << l << ' ' << r << '\n';
        }
    }

    return (flag && cnt == k);
}

int calc(int x, int n) {
    if(x <= n - 1) {
        return x * (x + 1) / 2;
    } else {
        return (x - (n - 1)) * (n - 1) + (n - 1) * n / 2;
    }
}

void solve() {
    cin >> n >> k;
    cin >> s;

    if(_C <= 3) {
        // cout << check(5, 4) << '\n';
        for(int len = n; len <= 15; len++) {
            for(int t = 0; t < (1 << len); t++) {
                if(check(t, len)) {
                    for(int i = len - 1; ~i; i--) {
                        cout << ((t >> i) & 1);
                    }
                    cout << '\n';
                    return ;
                }
            }
        }
        cout << "Impossible\n";
        return ;
    }

    if(_C <= 6) {
        if(n * (n + 1) / 2 - 1 > k) {
            cout << "Impossible\n";
            return ;
        }

        f[0] = 0;
        for(int i = 1; i <= k; i++) {
            f[i] = 114514191;

            for(int j = 1; calc(j, n) <= i; j++) {
                if(f[i] > f[i - calc(j, n)] + j + 1) {
                    f[i] = f[i - calc(j, n)] + j + 1;
                    from[i] = MP(j, i - calc(j, n));
                }
            }
        }

        while(k) {
            for(int i = 1; i <= from[k].first; i++) {
                cout << '0';
            }
            k = from[k].second;
            if(k) {
                cout << '1';
            }
        }

        cout << '\n';
        return ;
    }

    cout << "Impossible\n";
}

int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int _T;

    cin >> _C >> _T;

    while(_T--) {
        solve();
    }
}