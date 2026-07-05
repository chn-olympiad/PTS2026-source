#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int N, l, r, lst;
vector<int> ans, v;
bool o;

//int query(int l, int r) {return 0;}

int L(int q) {
    int q0 = q;
    while (lst < q0) {
        int i = l - 1;
        while (1) {
            q = query(i, N - 1) - 1;
            if (q == lst) {
                v.emplace_back(i), i--;
                continue;
            }
            ans[i] = lst + 1;
            for (int x = lst + 2; x <= min(q, q0); x++)
                ans[v.back()] = x, v.pop_back();
            lst = min(q, q0), l = i;
            break;
        }
    }
    return q;
}

int R(int q) {
    int q0 = q;
    while (lst < q0) {
        int i = r + 1;
        while (1) {
            q = query(0, i) - 1;
            if (q == lst) {
                v.emplace_back(i), i++;
                continue;
            }
            ans[i] = lst + 1;
            for (int x = lst + 2; x <= min(q, q0); x++)
                ans[v.back()] = x, v.pop_back();
            lst = min(q, q0), r = i;
            break;
        }
    }
    return q;
}

vector<int> perm(int n) {
    ans.resize(n), v.clear();
    l = lst = 0, r = o ? 0 : n - 1, N = n;
    while (l < r) {
        int mid = (l + r) >> 1;
        if (query(l, mid))
            r = mid;
        else l = mid + 1;
    }
    ans[l] = 0;
    int q = l ? query(0, r) - 1 : 0, d = 1;
    while (l || r < n - 1) {
        d ^= 1;
        if (q == lst) {
            if (d) q = query(0, r) - 1;
            else q = query(l, n - 1) - 1;
            d ^= 1;
        }
        if (d) q = R(q);
        else q = L(q);
    }
    return ans;
}

void init(int c, int t) {
    o = c == 9 || c == 10;
}

//int main() {return 0;}
