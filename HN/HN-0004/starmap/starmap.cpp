#include "starmap.h"

#include <vector>

constexpr int MAX_N = 500 + 2;
constexpr int MAX_S = 1 << 18;

int tmp[MAX_S], G[MAX_N];

std::vector<std::vector<int>> op;

void init(int c, int t) {
    return;
}

void starmap(int n, int m, int k, int p,
  std::vector<int> u, std::vector<int> v) {
    for (int i = 0; i < m; i++) {
        G[u[i] - 1] |= 1 << (v[i] - 1);
    }

    int tot = 0;

    for (int S = 1; S < 1 << n; S++) {
        if (__builtin_popcount(S) == k) {
            tmp[tot++] = S;
        }
    }

    op.clear();

    int ans = m;

    for (;;) {
        int T = -1;

        for (int t = 0; t < tot; t++) {
            int S = tmp[t], cnt = 0;

            for (int i = 0; i < n; i++) {
                if (S >> i & 1) {
                    cnt += G[i] & S;
                }
            }

            if (cnt << 1 < k * (k - 1) >> 1) {
                ans += (k * (k - 1) >> 1) - (cnt << 1);
                T = S;
                break;
            }
        }

        if (T < 0) {
            break;
        }

        std::vector<int> vec;

        int S = T;

        for (int i = 0; i < n; i++) {
            if (S >> i & 1) {
                vec.push_back(i + 1);
                G[i] ^= S & ((1 << (n - i - 1)) - 1) << (i + 1);
            }
        }

        op.push_back(vec);
    }

    report(ans);

    for (auto &vec : op) {
        invert(vec);
    }
}
