#include <bits/stdc++.h>

using namespace std;

const int kMaxN = 3e4 + 5;

mt19937 mrand(time(0) + 777);
int n = 1e3, a[kMaxN];

int main() {
    freopen("in.txt", "w", stdout);
    cout << "11 1\n" << n << '\n';
    iota(a, a + n, 0);
    shuffle(a, a + n, mrand);
    sort(a, a + 500, greater<int>());
    sort(a + 500, a + n);
    for (int i = 0; i < n; i++) {
        cout << a[i] << ' ';
    }
    return 0;
}
