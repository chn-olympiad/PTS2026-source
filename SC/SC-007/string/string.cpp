#include<bits/stdc++.h>
#define fup(i, bg, ed) for(int i = (bg); i <= (ed); i++)
#define fdn(i, bg, ed) for(int i = (bg); i >= (ed); i--)
#define mms(f, x) memset(f, x, sizeof f)
typedef long long lld;
typedef unsigned long long u64;
typedef double f64;
using namespace std;

struct AutoIO {
    AutoIO() {
        freopen("string.in", "r", stdin);
        freopen("string.out", "w", stdout);
        ios::sync_with_stdio(false);
        cin.tie(nullptr), cout.tie(nullptr);
    }
    ~AutoIO() {
        cout.flush();
        #ifdef Local
        cerr << clock() * 1000. / CLOCKS_PER_SEC << "ms" << "\n";
        #endif
    }
}__cdl_auto_io;

int cid, T;
int n, k;
string S;

namespace BF {
    void slv() {
        cin >> n >> k;
        cin >> S; S = S;
        fup(l, n, 15) {
            for(int T = 0; T < 1 << l; T++) {
                string M;
                fup(i, 0, l-1) M += char((T>>i&1)+'0'); 
                bool B = 0;
                fup(i, 0, l-n) {
                    B |= M.substr(i, n) == S;
                }
                if(B) {
                    int c = 0;
                    fup(L, 0, l-1) fup(R, L, l-1) {
                        c += M.substr(L, R-L+1) < S;
                    }
                    if(c == k) {
                        cout << M << "\n";
                        return ;
                    }
                }
            }
        }
        cout << "Impossible" << "\n";
    }
}

namespace Sol0 {
    const int N = 2010;
    const int K = 3010;
    bool f[N][K];
    int fr[N][K];
    int calc(int x) {
        if(x >= n) return calc(n-1) + (x - n + 1) * (n - 1);
        return x * (x + 1) / 2;
    }
    void slv() {
        mms(f, 0); mms(fr, 0);
        cin >> n >> k;
        cin >> S;
        // int cur = calc(n);
        const int lim = 2001;
        fup(i, n+1, lim) {
            if(calc(i-1) > k) break; 
            f[i][calc(i-1)] = 1;
        }
        // lld tot = 0;
        fup(i, n+1, lim) {
            if(f[i][k]) {
                // cerr << "Ciallo" << endl;
                vector<int> vec;
                int x = i, cur = k;
                while(x) {
                    vec.emplace_back(x);
                    int y = fr[x][cur];
                    // cerr << x << " " << cur << " " << y << "\n";
                    cur -= calc(x-y-1);
                    x = y;
                }
                reverse(vec.begin(), vec.end());
                int lst = 0;
                for(auto x : vec) {
                    if(lst) cout << 1;
                    fup(_, lst+1, x-1) cout << 0;
                    lst = x;
                }
                cout << "\n";
                return ;
            }
            fup(j, 0, k-1) if(f[i][j]) {
                fup(p, i+2, lim) {
                    // if(++tot % 1000000 == 0) cerr << tot << "\n";
                    if(j + calc(p-i-1) > k) break;
                    if(p-i-1 > n) break;
                    f[p][j+calc(p-i-1)] = 1;
                    fr[p][j+calc(p-i-1)] = i;
                }
            }
        }
        cout << "Impossible\n";
        cout.flush();
    }
}

namespace Sol1 {
    const int N = 2010;
    const int K = 3010;
    bool f[N][K][2][2];
    tuple<int, int, int, int> fr[N][K][2][2];
    int C2(int x) {
        return x * (x + 1) / 2;
    }
    int calc(int x) {
        if(x >= n) return calc(n-1) + (x - n + 1) * (n - 1);
        return C2(x);
    }
    void slv() {
        mms(f, 0); mms(fr, 0);
        cin >> n >> k;
        cin >> S;
        const int lim = 110;

        f[0][0][0][0] = 1;
        f[0][0][1][0] = 1;
        fup(i, 0, lim) fup(tp, 0, 1) {
            if(f[i][k][tp][1]) {
                int kk = k, op = 1;
                while(i) {
                    auto [ni, nk, ntp, nop] = fr[i][kk][tp][op];
                    fup(_, ni+1, i) cout << tp;
                    i=ni, kk=nk, tp=ntp, op=nop;
                }
                cout << "\n";
                return ;
            }
            fup(op, 0, 1) fup(j, 0, k-1) if(f[i][j][tp][op]){
                // cerr << i << " " << j << " " << tp << " " << op << "\n";
                fup(p, i+1, lim) {
                    if(tp == 1) {
                        int v = j + C2(p) - C2(i);
                        if(v > k) break;
                        f[p][v][0][op] = 1;
                        fr[p][v][0][op] = { i, j, tp, op };
                    } else {
                        int v = j;
                        if(p - i >= n) {
                            v += C2(i+n-1) - C2(i);
                            v += (p-(i+n)+1) * (n - 1);
                            if(v > k) break;
                            f[p][v][1][1] = 1;
                            fr[p][v][1][1] = { i, j, tp, op };
                        } else {
                            v += C2(p) - C2(i);
                            if(v > k) break;
                            f[p][v][1][op] = 1;
                            fr[p][v][1][op] = { i, j, tp, op };
                        }
                    }
                }
            }
        }

        cout << "Impossible\n";
        cout.flush();
    }
}

main() {
    cin >> cid >> T;
    if(cid <= 3) {
        fup(tc, 1, T) BF::slv();
    } else if(cid <= 6) {
        fup(tc, 1, T) Sol0::slv();
    } else if(cid <= 9) {
        fup(tc, 1, T) Sol1::slv();
    }
}