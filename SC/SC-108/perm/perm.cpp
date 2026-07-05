#include "perm.h"
#include <cstdio>
#include <random>
#include <algorithm>

std::mt19937 rnd(55616);

void init(int c, int t) {
    return ;
}

std::vector<int> perm(int n) {
    if (n == 1)
        return std::vector<int>{0};
    if (n == 2) {
        if (query(0, 0) == 1)
            return std::vector<int>{0, 1};
        return std::vector<int>{1, 0};
    }
    if (n == 3) {
        if (query(0, 0) == 1) {
            if (query(0, 1) == 2)
                return std::vector<int>{0, 1, 2};
            else
                return std::vector<int>{0, 2, 1};
        }
        else {
            if (query(0, 1) == 2)
                return std::vector<int>{1, 0, 2};
            else {
                if (query(1, 2) == 2) {
                    if (query(1, 1) == 1)
                        return std::vector<int>{2, 0, 1};
                    else
                        return std::vector<int>{2, 1, 0};
                }
                else
                    return std::vector<int>{1, 2, 0};
            }
        }
    }
    if (n == 4) {
        if (query(0, 0) == 1) {
            if (query(0, 1) == 2) {
                if (query(0, 2) == 3)
                    return std::vector<int>{0, 1, 2, 3};
                else
                    return std::vector<int>{0, 1, 3, 2};
            }
            else {
                if (query(0, 2) == 3)
                    return std::vector<int>{0, 2, 1, 3};
                else {
                    if (query(0, 2) == 2)
                        return std::vector<int>{0, 3, 1, 2};
                    else
                        return std::vector<int>{0, 2, 3, 1}; // {0, 3, 2, 1}
                }
            }
        }
        else {
            if (query(0, 1) == 2) {
                if (query(0, 2) == 3)
                    return std::vector<int>{1, 0, 2, 3};
                else
                    return std::vector<int>{1, 0, 3, 2};
            }
            else {
                if (query(0, 2) == 3)
                    return std::vector<int>{1, 2, 0, 3};
                else
                    return std::vector<int>{1, 3, 2, 0};
            }
        }
    }
    std::vector<int> ans(n);
    for (int i = 0; i < n; i++)
        ans[i] = i;
    int x = rnd() % n;
    for (int i = 1; i <= x; i++)
        std::swap(ans[rnd() % n], ans[rnd() % n]);
    return ans;
}