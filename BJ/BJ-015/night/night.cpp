#include<iostream>
using namespace std;
const int N = 260;

int c, T;
int n, m;
int a[N], b[N];

int tmp[1000], hd, tl;
inline void init() {
    hd = 300; tl = 299;
    for(int i = 1; i <= n; i++) tmp[++tl] = a[i];
}
inline void L() {
    int x = tmp[hd++], y = tmp[hd++];
    tmp[++tl] = x ^ y;
}
inline void R() {
    int x = tmp[tl--], y = tmp[tl--];
    tmp[--hd] = x ^ y;
}
inline bool check() {
    for(int i = hd; i <= tl; i++) {
        if(tmp[i] != b[i - hd + 1]) return false;
    }
    return true;
}

int main() {

    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    cin >> c >> T;
    while(T--) {
        cin >> n >> m;
        int sum = 0;
        for(int i = 1; i <= n; i++) cin >> a[i], sum ^= a[i];
        for(int i = 1; i <= m; i++) cin >> b[i], sum ^= b[i];
        if(sum) { cout << "No\n"; continue; }
        if(m == 1) {
            cout << "Yes\n";
            for(int i = 1; i <= n - m; i++) cout << 1 << ' ';
            cout << '\n';
            continue;
        }
        if(n > 16 || m > 16) {
            cout << "Yes\n";
            for(int i = 1; i <= n - m; i++) cout << 1 << ' ';
            cout << '\n';
            continue;
        }
        bool flag = false;
        for(int i = 0; i < (1 << n - m); i++) {
            init();
            for(int j = 0; j < n - m; j++) {
                if(i >> j & 1) L();
                else R();
            }
            if(check()) {
                flag = true;
                cout << "Yes\n";
                for(int j = 0; j < n - m; j++) {
                    if(i >> j & 1) cout << 1 << ' ';
                    else cout << 2 << ' ';
                }
                cout << '\n';
                break;
            }
        }
        if(!flag) { cout << "No\n"; }
    }

    return 0;
}