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
        freopen("night.in", "r", stdin);
        freopen("night.out", "w", stdout);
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

const int N = 260;
int n, m;
int a[N], b[N];

namespace SolBF {
    int c[N];
    void slv() {
        for(int S = 0; S < 1 << (n-m); S++) {
            int L = n+1, R = n+n;
            fup(i, 1, n) c[i+n] = a[i];
            fup(i, 1, n-m) {
                if(S >> (i-1) & 1) {
                    c[--L] = c[R] ^ c[R-1];
                    R -= 2;
                } else {
                    c[++R] = c[L] ^ c[L+1];
                    L += 2;
                }
            }
            fup(i, L, R) if(b[i-L+1] != c[i]) goto fail;
            cout << "Yes\n";
            fup(i, 1, n-m) cout << (S >> (i-1) & 1) + 1 << " ";
            cout << "\n";
            return ;
            fail:;
        }
        cout << "No\n";
    }
}

namespace Sola {
    void slv() {
        int s = 0;
        fup(i, 1, n) s ^= a[i];
        if(s == b[1]) {
            cout << "Yes" << "\n";
            fup(i, 1, n-1) cout << 1 << " ";
            cout << "\n";
        } else {
            cout << "No\n";
        }
    }
}
namespace SolB {
    int s[N];
    int f[N][N], fr[N][N];
    void slv() {
        fup(i, 1, n) s[i] = s[i-1] ^ a[i];
        mms(f, 0), mms(fr, 0);
        // f[3][3] = 1;
        int x = 3;
        while(x < m - 1 && a[x+1] == b[x+1]) ++x;
        f[x][x] = 1;
        fup(i, x, m-1) {
            fup(j, x, n) if(f[i][j]) {
                for(int p = j + 4; p <= n; p += 3) {
                    if(((s[p] ^ s[j]) == b[i+1])) {
                        f[i+1][p] = 1;
                        fr[i+1][p] = j;
                    }
                }
            }
        } 
        if(f[m][n]) {
            cout << "Yes\n";
            int cx = m, cy = n;
            // // vector<int> vec;
            int c = 0;
            while(cx > x) {
                int d = cy - fr[cx][cy];
                ++c;
                fup(i, 1, d/3-1) cout << 2 << " " << 2 << " " << 1 << " ";
                cout << 2 << " " << 2 << " ";
                cy=fr[cx][cy], --cx; 
            }
            fup(i, 1, c) cout << 1 << " ";
            // fup(i, 1, n-m) cout << 1 << " ";
            cout << "\n";
        } else {
            cout << "No\n";
        }
    }
}

main() {
    int cid, T;
    cin >> cid >> T;
    fup(tc, 1, T) {
        cin >> n >> m;
        fup(i, 1, n) cin >> a[i];
        fup(i, 1, m) cin >> b[i];
        if(m == 0) {
            cout << "Yes\n\n";
        } else {
            switch(cid) {
                case 1:
                case 2:
                    SolBF::slv();
                    break;
                case 3:
                    Sola::slv();
                    break;
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                    SolB::slv();
            }
        }
    }
    
}