#include <bits/stdc++.h>
#define ll long long 
#define fi first
#define se second
#define PII pair<int, int>
#define PLL pair<ll, ll>
#define mk make_pair
#define INF 0x3f3f3f3f
#define INFx 0x3f3f3f3f3f3f3f3f
using namespace std;

int read(); // choose to use
void write(int x);

const int N = 260;

int n, m;
int a[N], b[N];

// subtask1 3 4pts
void solve1() {
    int sum = 0;
    for (int i = 1; i <= n; i ++) {
        sum ^= a[i];
    }
    if (sum != b[1]) {
        cout << "No" << '\n';
    }
    else {
        cout << "Yes" << '\n';
        for (int i = 1; i <= n - m; i ++) {
            cout << 1 << " ";
        }
        cout << '\n';
    }
}

// subtask2 4 4pts
void solve2() {
    int pos = -1;
    for (int i = 1; i <= n; i ++) {
        int sum = 0;
        for (int j = i, k = 1; j <= i + n - 1; j ++) {
            sum ^= a[j];
            if (k <= m && sum == b[k]) sum = 0, k ++;
        }
        if (!sum) {pos = i; break;} 
    }

    if (pos == -1) {
        cout << "No" << '\n';
    }
    else {
        cout << "Yes" << '\n';
        for (int i = 1; i <= n - m; i ++) cout << 1;
        cout << '\n';
    }
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i ++) {
        cin >> a[i];
        a[i + n] = a[i];
    }
    for (int i = 1; i <= m; i ++) {
        cin >> b[i];
    }

    if (m == 1) solve1();
    else solve2();
}

int main() {
    // freopen("sample.in", "r", stdin);
    // freopen("sample.out", "w", stdout);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    int c, t;
    cin >> c >> t;
    while (t --) solve();

    return 0;
}

int read() {
    int x = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') {
        if (ch == '-') f = -1;
        ch = getchar();
    }
    while ('0' <= ch && ch <= '9') {
        x = x * 10 + ch - '0';
        ch = getchar();
    }
    return x * f;
}

void write(int x) {
    if (x < 0) x = -x, putchar('-');
    if (x > 9) write(x / 10);
    putchar(x % 10 + '0');
}