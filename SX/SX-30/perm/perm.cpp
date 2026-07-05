#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

const int T = 10, N = 3e4;

int qry[N + 5];

bool lst[N + 5];

void init(int c, int t) {}

vector<int> perm(int n) {
    memset(lst, 0, sizeof(lst));
    vector<int> ans(n, -1);
    qry[0] = n;
    for (int i = 1; i < n; i++)
        qry[i] = query(i, n - 1);
    for (int i = 1; i < n; i++)
        if (qry[i] != qry[i - 1]) {
            for (int j = qry[i] + 1; j <= qry[i - 1] - 1; j++)
                lst[j] = true;
            ans[i - 1] = qry[i];
        }
    for (int i = 0, j = n - 1; i < n; i++)
        if (lst[i]) {
            while (j >= 0 && ans[j] != -1)
                j--;
            ans[j] = i;
        }
    return ans;
}
