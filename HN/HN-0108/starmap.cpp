#include <algorithm>
#include "starmap.h"
#include <iostream>
#include <cstring>
#include <climits>
#include <random>
#include <vector>
#include <cmath>
#include <time.h>
#define ll long long
#define endl '\n'
#define pb push_back

using namespace std;
const int N = 9;
int a[N][N], b[N][N], cnt, n, m, k, p;
vector <vector<int> > ch, ansrd;
vector <int> vec;

void report(int x);
void invert(std::vector <int> S);
void init(int c, int T) {
    return void();
}

inline void dfs(int x) {
    if (cnt == k) {
        ch.pb(vec);
        return void();
    }
    if (x == n + 1) return void();
    cnt ++; vec.pb(x); dfs(x + 1);
    cnt --; vec.pop_back(); dfs(x + 1);
}

inline void change(vector <int> ve) {
    int siz = ve.size();
    for (int i = 0; i < siz; i ++)
        for (int j = i + 1; j < siz; j ++) {
            int x = ve[i], y = ve[j];
            if (x > y) swap(x, y);
            b[x][y] ^= 1;
        }
            
}
inline int Sum() {
    int sum = 0;
    for (int i = 1; i <= n; i ++)
        for (int j = i + 1; j <= n; j ++)
            sum += b[i][j];
    return sum;
}

void starmap(int N, int M, int K, int P, std::vector<int> u, std::vector<int> v) {
    srand(time(0));
    memset(a, 0, sizeof(a));
    n = N; m = M; k = K; p = P;
    for (int i = 0; i < m; i ++) {
        int x, y;
        x = u[i]; y = v[i];
        if (x > y) swap(x, y);
        a[x][y] = 1;
    }    

    dfs(1);
    ll mx = 0;
    ansrd.clear();
    for (int T = 1; T <= 15000; T ++) {
        random_shuffle(ch.begin(), ch.end());
        for (int i = 1; i <= n; i ++)
            for (int j = i; j <= n; j ++)
                b[i][j] = a[i][j];
        //better shuffle better answer
        for (int i = 0; i < ch.size(); i ++) {
            change(ch[i]);
            // if (T <= 3) cout << i << ' ' << Sum() << endl;
            if (Sum() > mx) {
                mx = Sum();
                ansrd.clear();
                for (int j = 0; j <= i; j ++)
                    ansrd.pb(ch[j]);
            }
        }
    }

    report(mx);
    for (auto i: ansrd)
        invert(i);

    return void();
}