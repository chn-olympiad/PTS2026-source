#include <bits/stdc++.h>

using namespace std;
const int N = 255; 
int n, m, f[N][N], a[N*2], b[N*2], tmp[N], s[N], pre[N][N]; 
vector <int> tx; 

void shf (int *a, int l, int r, int k) {
    int len = r-l+1; 
    for (int j = l;j <= r;j++) tmp[j-l] = a[j]; 
    for (int j = 0;j < len;j++) a[((j+k)%len+len)%len+l] = tmp[j]; 
}
int xs (int l, int r) { return s[r]^s[l-1]; }

void print_f (int x, int o); 
void print_g (int x, int o); 

void print_g (int x, int o) {
    if (x == 1) return; 
    tx.push_back(o); 
    print_f(x-2, o^1); print_f(2, o^1); 
}

void print_f (int x, int o) {
    tx.push_back(o); 
    print_g(x-1, o^1); 
}

void print (vector <int> ans) {
    if (ans.empty()) return; 
    int x = ans.back(); 
    ans.pop_back(); 
    tx.push_back(0); 
    print(ans); 
    print_f(x-2, 1); print_f(2, 1); 
}

void solveB () {
    cin >> n >> m; tx.clear(); 
    for (int i = 1;i <= n;i++) cin >> a[i]; 
    for (int i = 1;i <= m;i++) cin >> b[i]; 
    shf(a, 1, n, -1); shf(b, 1, m, -1); 
    for (int i = 1;i <= n;i++) s[i] = s[i-1]^a[i]; 
    memset(f, 0, sizeof f); 
    f[m+1][n+1] = 1; f[m][n] = 1; pre[m][n] = 1; 
    for (int i = m;i >= 2;i--) {
        for (int j = 2;j <= n;j++) {
            for (int z = 4;z+j <= n+1;z += 3) {
                if (f[i+1][j+z] && xs(j, j+z-1) == b[i]) {
                    f[i][j] = 1; 
                    pre[i][j] = z; 
                    break; 
                }
            }
        }
    }
    for (int i = 1;i <= m;i++) {
        if (a[i] != b[i]) break; 
        if (f[i+1][i+1]) {
            cout << "Yes\n"; 
            vector <int> ans; 
            int p = i+1, j = i+1; 
            while (p <= m) {
                ans.push_back(pre[p][j]); 
                p++; j += ans.back(); 
            }
            int x = ans.back(); ans.pop_back(); 
            print(ans); 
            while (x > 1) {
                tx.push_back(1); tx.push_back(0); tx.push_back(1); 
                x -= 3; 
            }
            reverse(tx.begin(), tx.end()); 
            for (int j : tx) cout << j+1 << " ";
            cout << "\n"; 
            return; 
        }
    }
    cout << "No\n"; 
}

void solve0 () {
    cin >> n >> m; 
    for (int i = 1;i <= n;i++) cin >> a[i]; 
    for (int i = 1;i <= m;i++) cin >> b[i]; 
    for (int s = 0;s < (1<<n-m);s++) {
        deque <int> q; 
        for (int i = 1;i <= n;i++) q.push_back(a[i]); 
        for (int i = 0;i < n-m;i++) {
            int o = (s>>i&1)+1;
            if (o == 1) {
                int x = q.front(); q.pop_front(); 
                int y = q.front(); q.pop_front(); 
                q.push_back(x^y); 
            } 
            else {
                int x = q.back(); q.pop_back(); 
                int y = q.back(); q.pop_back(); 
                q.push_front(x^y); 
            }
        }
        int fl = 1; 
        for (int i = 0;i < m;i++) if (q[i] != b[i+1]) { fl = 0; break; }
        if (fl) {
            cout << "Yes\n"; 
            for (int i = 0;i < n-m;i++) cout << (s>>i&1)+1 << " "; cout << "\n"; 
            return; 
        }
    }
    cout << "No\n"; 
}

void solve1 () {
    cin >> n >> m; 
    int sm = 0; 
    for (int i = 1;i <= n;i++) cin >> a[i], sm ^= a[i]; 
    for (int i = 1;i <= m;i++) cin >> b[i]; 
    if (sm == b[1]) {
        cout << "Yes\n"; 
        for (int i = 1;i <= n-m;i++) cout << "1 "; cout << "\n";
    }
    else cout << "No\n";
}

int main () {
    freopen("night.in", "r", stdin); 
    freopen("night.out", "w", stdout); 
    int c, T; cin >> c >> T;
    while (T--) {
        if (7 <= c && c <= 11) solveB(); 
        else if (c <= 2) solve0();
        else if (c == 3) solve1();
        else cout << "No\n"; 
    }
    return 0; 
}