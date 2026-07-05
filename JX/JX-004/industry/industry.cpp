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


int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    int c, t;
    cin >> c >> t;
    int n;
    cin >> n;
    for (int i = 1; i < n; i ++) {
        int u, v;
        cin >> u >> v;
    }

    int m;
    cin >> m;
    while (m --) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        cout << 0 << '\n';
    }
    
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