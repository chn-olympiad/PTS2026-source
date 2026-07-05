#include <bits/stdc++.h>
using namespace std;
int a[255], b[255], _[255]; deque<int> dq;
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int C, T; cin >> C >> T; while(T--) {
        int n, m, xa = 0, xb = 0; cin >> n >> m;
        for(int i = 1;i <= n;i++) cin >> a[i], xa ^= a[i];
        for(int i = 1;i <= m;i++) cin >> b[i], xb ^= b[i];
        if(xa != xb) { cout << "No\n"; continue; }
        if(n > 20 || m == 1) {
            cout << "Yes\n";
            for(int i = 1;i <= n-m;i++) cout << 1 << " ";
            cout << endl; continue;
        }
        if(n == m) {
            bool ans = 1;
            for(int i = 1;i <= n;i++) ans &= (a[i] == b[i]);
            cout << (ans ? "Yes\n\n" : "No\n\n"); continue;
        } bool ans = 0; 
        for(int i = 0;i < (1 << (n-m));i++) {
            while(!dq.empty()) dq.pop_front();
            for(int j = 1;j <= n;j++) dq.push_back(a[j]);
            for(int j = 0;j < (n-m);j++)
                if((i >> j) & 1) {
                    int p = dq.back(); dq.pop_back();
                    int q = dq.back(); dq.pop_back();
                    dq.push_front(p ^ q);
                } else {
                    int p = dq.front(); dq.pop_front();
                    int q = dq.front(); dq.pop_front();
                    dq.push_back(p ^ q);
                }
            bool can = 1;
            for(int j = 1;j <= m;j++)
                can &= (dq.front() == b[j]), dq.pop_front();
            if(can) {
                ans = 1;
                for(int j = 0;j < (n-m);j++)
                    if((i >> j) & 1) _[j+1] = 2; else _[j+1] = 1;
                break;
            }
        } cout << (ans ? "Yes" : "No") << endl;
        if(ans) {
            for(int j = 1;j <= n-m;j++) cout << _[j] << " \n"[j == n-m];
        }
    }
    return 0;
}