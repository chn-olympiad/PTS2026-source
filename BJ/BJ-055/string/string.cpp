#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<queue>
#include<map>
#include<set>
#include<bitset>
#include<algorithm>
// #define int long long
#define fopen(x) freopen(x".in", "r", stdin); freopen(x".out", "w", stdout);
#define pii pair<int, int>
#define fi first
#define se second

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;

int nxt[205], cnt[205], n, K, ns[205][2];

string s;

struct Node {
    int x, j, k, c;
    bool operator==(Node b)const {
        return x == b.x && j == b.j && k == b.k && c == b.c;
    }
} ;

int pre[201][401][3001][2];

int id(int x, int j, int k, int c) {
    return x * 401 * 3001 * 2 + j * 3001 * 2 + k * 2 + c;
}
Node nd(int i) {
    return (Node){ i / 401 / 3001 / 2, (i / 3001 / 2) % 401, (i / 2) % 3001, i % 2 };
}

queue<Node> q;

inline void get(int x, int j, int k, int c, int e, int& x_, int& j_, int& k_, int& c_) {
    x_ = ns[x][e], j_ = j, k_ = k, c_ = c;
    if(e == 0) j_ += cnt[x] - cnt[x_] + 1;
    if(x_ == n) x_ = nxt[x_], c_ = 1;
    k_ += j_ + cnt[x_];
}

bool chk(Node pr, int e, int x, int j, int k, int c) {
    int x_, j_, k_, c_;
    get(pr.x, pr.j, pr.k, pr.c, e, x_, j_, k_, c_);
    if(x_ == x && j_ == j && k_ == k && c_ == c) return true;
    return false;
}

void work() {
    memset(pre, 0xff, sizeof(pre));
    while(!q.empty()) q.pop();
    memset(nxt, 0, sizeof(nxt));
    memset(ns, 0, sizeof(ns));
    memset(cnt, 0, sizeof(cnt));
    cin >> n >> K >> s;
    s = " " + s;
    nxt[0] = -1;
    for(int i = 1; i <= n; i++) {
        for(int j = nxt[i - 1]; ~j; j = nxt[j]) {
            if(s[i] == s[j + 1]) {
                nxt[i] = j + 1;
                break;
            }
        }
        cnt[i] = cnt[nxt[i]] + 1;
    }

    for(int i = 0; i < n; i++) ns[i][s[i + 1] & 1] = i + 1;
    for(int i = 0; i < n; i++) {
        for(int j = i; ~j; j = nxt[j]) {
            if(s[j + 1] != s[i + 1]) {
                ns[i][(s[i + 1] & 1) ^ 1] = j + 1;
                break;
            }
        }
    }

    int ax = -1, aj = -1;

    q.push((Node){ 0, 0, 0, 0 });
    while(!q.empty()) {
        Node r = q.front(); q.pop();
        int x = r.x, j = r.j, k = r.k, c = r.c;
        int flg = 0;
        for(int e = 0; e <= 1; e++) {
            int x_, j_, k_, c_;
            get(x, j, k, c, e, x_, j_, k_, c_);
            if(pre[x_][j_][k_][c_] == -1 && k_ <= K && j_ <= 400) {
                pre[x_][j_][k_][c_] = id(x, j, k, c);
                q.push((Node){x_, j_, k_, c_});
                if(k_ == K && c_) {
                    flg = 1;
                    ax = x_;
                    aj = j_;
                    break;
                }
            }
        }
        if(flg) break;
    }

    if(ax == -1) {
        cout << "Impossible\n";
        return ;
    }

    string t;

    int x = ax, j = aj, k = K, c = 1;
    while(x || j || k || c) {
        Node pr = nd(pre[x][j][k][c]);
        if(chk(pr, 0, x, j, k, c)) {
            t += '0';
        }
        else if(chk(pr, 1, x, j, k, c)) {
            t += '1';
        }
        else {
            cout << "#\n";
            exit(0);
        }
        x = pr.x, j = pr.j, k = pr.k, c = pr.c;
    }
    reverse(t.begin(), t.end());
    cout << t << '\n';
}

signed main() {
    // int st = clock();
    fopen("string");
    ios::sync_with_stdio(false); cin.tie(0);
    int cid, _; cin >> cid >> _; while(_--) work();
    // cerr << (1.0 * (clock() - st) / CLOCKS_PER_SEC) << endl;
}