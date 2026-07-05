#include <iostream>
#include <string>

using namespace std;

const int inf = 1e9 + 7;
/*
int fast_io = []() {
    cin.tie(0) -> sync_with_stdio(false);
    return 0;
}();*/

int file_io = []() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    return 0;
}();

int C, T;

void solve_A();
void solve_B();
void solve_C();
void solve_D();
void solve_0();

string check_A(int m, int n, int k, string s);

int main() {
    cin >> C >> T;
    
    if (C <= 3)       solve_A();
    else if (C <= 6)  solve_B();
    else if (C <= 9)  solve_C();
    else if (C <= 12) solve_D();/*
    else              solve__();*/
    else              solve_0();
}

void solve_A() {
    while (T--) {
        int n, k;
        string s;
        cin >> n >> k >> s;

        bool imp = true;

        for (int m = n; m <= 15; m++) {
            string ck = check_A(m, n, k, s);
            if (ck != "") {
                cout << ck << '\n';
                imp = false;
                break;
            }
        }

        if (imp) cout << "Impossible\n";
    }
}

void solve_B() {
    while (T--) {
        int n, k;
        string s;
        cin >> n >> k >> s;
        
        int ini = n * (n + 1) / 2 - 1;
        if (k < ini) {
            cout << "Impossible\n";
            continue;
        }
        k -= ini;
        
        int f[2003]; f[0] = 0;
        for (int i = 1; i <= k; i++) f[k] = inf;

        for (int j = n - 1; j <= k; j++) {
            f[j] = min(f[j], f[j - n + 1] + 1);
        }

        for (int i = n - 1; i; i--) {
            int w = i * (i + 1) / 2;
            for (int j = w; j <= k; j++) {
                f[j] = min(f[j], f[j - w] + 1 + i);
            }
        }

        

        if (f[k] > 1e9) {
            cout << "Impossible\n";
            continue;
        }

        string res = s;

        while (k >= n - 1 && f[k] == f[k - n + 1] + 1) {
            res.push_back('0');
            k -= n - 1;
        }

        for (int i = n - 1; i; i--) {
            int w = i * (i + 1) / 2;
            while (k >= w && f[k] == f[k - w] + i + 1) {
                res.push_back('1');
                for (int j = 0; j < i; j++) {
                    res.push_back('0');
                }
                k -= w;
            }
        }

        cout << '#' << k << '\n';
        
        cout << res << '\n';
    }
}

void solve_C() {

}

void solve_D() {

}

void solve__() {

}

void solve_0() {
    while (T--) {
        cout << "Impossible\n";
    }
}

string check_A(int m, int n, int k, string s) {
    int hs = 0;
    for (int i = 0; i < n; i++) {
        hs = (hs << 1) + (s[i] - '0');
    }

    for (int i = 0; i < (1 << m); i++) {
        bool inc = false;
        for (int j = 0; j <= m - n; j++) {
            if (((i >> j) & ((1 << n) - 1)) == hs) {
                inc = true;
                break;
            }
        }
        if (!inc) continue;
        
        string th = "";
        for (int j = m - 1; j >= 0; j--) {
            th.push_back(((i >> j) & 1) + 48);
        }

        int cnt = 0;
        for (int j = 0; j < m; j++) {
            string tmp = "";
            tmp.push_back(th[j]);
            if (tmp < s) cnt++;
            else continue;
            
            int r = j + 1;
            while (r < m) {
                // if (k == 9) cout << "#1\n";
                tmp.push_back(th[r]);
                if (tmp < s) cnt++;
                else break;
                r++;
            }
        }

        if (cnt == k) return th;
    }

    return "";
}