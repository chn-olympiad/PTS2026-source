#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

int C = 0, T = 0;

void init(int c, int t) {
    C = c, T = t;
}

int qry(int l, int r) {
    return query(l - 1, r - 1);
}

namespace Solution1 {
    const int N = 15;
    int RangeMex[N][N];
    bool vis[N];

    vector<int> solve(int n) {
        vector<int> ans;

        if (n == 1) {
            ans.push_back(0);
            return ans;
        } else if (n == 2) {
            if (qry(1, 1) == 0) {
                ans.push_back(1);
                ans.push_back(0);
            } else {
                ans.push_back(0);
                ans.push_back(1);
            }
            return ans;
        }

        for (int l = 1; l <= n; ++l) {
            for (int r = l; r <= n; ++r) {
                RangeMex[l][r] = qry(l, r);
            }
        }

        int pos_0, pos_1;
        for (int i = 1; i <= n; ++i) {
            if (RangeMex[i][i] != 0) {
                pos_0 = i;
                break;
            }
        }

        if (RangeMex[1][pos_0] <= 1) {
            // 1 in [pos_0 + 1, n]

            pos_1 = pos_0 + 1;
            while (RangeMex[pos_0][pos_1] <= 1 && pos_1 < n) ++pos_1;
        } else {
            // 1 in [1, pos_0 - 1]

            pos_1 = pos_0 - 1;
            while (RangeMex[pos_1][pos_0] <= 1 && pos_1 > 1) --pos_1;
        }

        vector<int> now_p;
        for (int i = 2; i < n; ++i) now_p.push_back(i);

        ans.resize(n);
        do {
            int ptr = 0;
            for (int i = 1; i <= n; ++i) {
                if (i == pos_0) {
                    ans[i - 1] = 0;
                } else if (i == pos_1) {
                    ans[i - 1] = 1;
                } else {
                    ans[i - 1] = now_p[ptr++]; 
                }
            }

            bool flag = true;

            for (int l = 1; l <= n; ++l) {
                int Mex = 0;
                for (int r = l; r <= n; ++r) {
                    vis[ans[r - 1]] = true;
                    while (vis[Mex]) ++Mex;
                    if (Mex != RangeMex[l][r]) {
                        flag = false;
                        break;
                    }
                }
                for (int r = l; r <= n; ++r) vis[ans[r - 1]] = false;
                if (!flag) break;
            }

            if (flag) {
                return ans;
            }
        } while (next_permutation(now_p.begin(), now_p.end()));

        ans.clear();
        return ans;
    }
}

namespace SolutionA {
    const int N = 3e4 + 5;
    int mex[N];

    struct Stack {
        int st[N], tp;
        
        Stack() { tp = 0; }
        void clear() { tp = 0; }
        void push(int x) { st[++tp] = x; }
        int top() { return st[tp--]; }
    } positions;

    vector<int> solve(int n) {
        for (int i = 2; i <= n; ++i) {
            mex[i] = qry(1, i);
        }
        mex[1] = 1;

        vector<int> ans(n);
        positions.clear();
        ans[0] = 0;
        for (int i = 2; i <= n; ++i) {
            positions.push(i - 1);
            if (mex[i] != mex[i - 1]) {
                for (int j = mex[i - 1]; j < mex[i]; ++j) {
                    int now = positions.top();
                    ans[now] = j;
                }
            }
        }

        return ans;
    }
}

namespace SolutionB {
    vector<int> solve(int n) {
        vector<int> ans;

        int lg = 0, tn = n;
        while (tn) ++lg, tn >>= 1;
        int pos = 0;
        for (int step = (1 << (lg - 1)); step && pos + step <= n; step >>= 1) {
            int l = 1, r = step;
            if (qry(1, pos + step) == 0) pos += step;
        }
        ++pos;

        ans.resize(n);
        int l = pos, r = pos;
        ans[pos - 1] = 0;
        for (int i = 1; i < n; ++i) {
            if (qry(l, n) != i) {
                ans[++r - 1] = i;
            } else {
                ans[--l - 1] = i;
            }
        }
        
        return ans;
    }

    vector<int> solve2(int n) {
        vector<int> ans;

        ans.resize(n);
        int l = 1, r = n;
        for (int i = n - 1; i >= 1; --i) {
            if (qry(l, r - 1) == i) {
                ans[r - 1] = i;
                --r;
            } else {
                ans[l - 1] = i;
                ++l;
            }
        }
        ans[l - 1] = 0;
        return ans;
    }
}

vector<int> perm(int n) {
    if (n <= 10) {
        return Solution1::solve(n);
    } else if (C == 9 || C == 10) {
        return SolutionA::solve(n);
    } else if (C == 11 || C == 12) {
        return SolutionB::solve2(n);
    }
}