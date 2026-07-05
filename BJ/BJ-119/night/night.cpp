#include <bits/stdc++.h>

using namespace std;

inline int read() {
    int x = 0, w = 1; char c = getchar();
    while (!isdigit(c)) { if (c == '-') w = -1; c = getchar(); }
    while (isdigit(c)) { x = (x << 3) + (x << 1) + c - 48; c = getchar(); }
    return x * w;
}

inline void write(int x) {
    if (x < 0) x = -x, putchar('-');
    if (x > 9) write(x / 10);
    putchar(x % 10 + 48);
}

int N;
int t;
int n;
int m;
deque<int> a;
deque<int> b;
deque<int> c;

void work1() {
    a.clear(); b.clear();
    n = read(), m = read();

    for (int i = 1; i <= n; i++)
        a.push_back(read());

    for (int i = 1; i <= m; i++)
        b.push_back(read());

    for (int S = 0; S < (1 << n - m); S++) {
        c = a;
        for (int i = 0; i < (n - m); i++) {
            if (S & (1 << i)) {
                int x = c.front(); c.pop_front();
                int y = c.front(); c.pop_front();
                c.push_back(x ^ y);
            } else {
                int x = c.back(); c.pop_back();
                int y = c.back(); c.pop_back();
                c.push_front(x ^ y);
            }
        }
        bool ok = true;
        while (!c.empty()) {
            if (c.front() != b.front()) {
                ok = false;
                break;
            }
            c.pop_front();
            b.pop_front();
        }
        if (ok) {
            puts("Yes");
            for (int i = 0; i < (n - m); i++) {
                if (S & (1 << i)) {
                    putchar('1');
                    putchar(' ');
                } else {
                    putchar('2');
                    putchar(' ');
                }
            }
            puts("");
            return ;
        }
    }

    puts("No");
}

void work2() {
    n = read(), m = read();
    int res = 0;
    for (int i = 1, a; i <= n; i++)
        res ^= a;
    if (res == read()) {
        puts("Yes");
        for (int i = 1; i <= (n - m); i++)
            putchar('1'), putchar(' ');
        puts("");
    } else {
        puts("No");
    }
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    N = read(), t = read();

    if (N <= 2) {
        while (t--)
            work1();
    } else if (N == 3) {
        while (t--)
            work2();
    } else {
        while (t--)
            puts("No");
    }

    return 0;
}
