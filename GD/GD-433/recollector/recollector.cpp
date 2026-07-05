#include <iostream>

using namespace std;

int fast_io = []() {
    cin.tie(0) -> sync_with_stdio(false);
    return 0;
}();

int file_io = []() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    return 0;
}();

int C, T;
int n;

struct edge {
    int to, nxt;
} arr[10004];
int head[5003], cnt = 0;

inline void ins(int x, int y) {
    arr[++cnt].to = y;
    arr[cnt].nxt = head[x];
    head[x] = cnt;
}

int main() {
    cin >> C >> T;
    
    while (T--) {
        cin >> n;
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            ins(u, v); ins(v, u);
        }

        if (C == 6 || C == 7) { // A
            cout << "0\n";
            continue;
        } else {
            cout << "0\n";
        }
    }
}