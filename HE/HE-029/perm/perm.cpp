#include "perm.h"
#include <iostream>
#include <vector>

using namespace std;

const int N = 40000 + 10;

int C, T, w[N];
bool vis[N];

void init(int c, int t) {
    C = c, T = t;
    return ;
}

std::vector<int> perm(int n) {
    vector <int> ans;
    int last = -1, asd = 0;
    for (int i = 0; i < n; i++) w[i] = -1, vis[i] = 0;
    int nw = n - 1;
    for (int i = n - 2; ~i; i--)
    {
        int x = query(0, i);
        if (x != last)
        {
            w[i + 1] = x;
            last = x;
        }
        asd = i + 1;
        if (x == 0) break;
    }
    last = -1;
    for (int i = 1; i <= asd; i++)
    {
        int x = query(i, n - 1);
        if (x != last)
        {
            w[i - 1] = x;
            last = x;
        }
    }
    for (int i = 0; i < n; i++) if (w[i] != -1) vis[w[i]] = 1;
    for (int i = n - 1; i; i--)
    {
        for (int j = 0; j < asd; j++)
        {
            if (w[j] == i)
            {
                for (int k = j + 1; w[k] == -1; k++)
                {
                    while (vis[nw]) --nw;
                    vis[nw] = 1;
                    w[k] = nw;
                }
            }
        }
        for (int j = asd + 1; j < n; j++)
        {
            if (w[j] == i)
            {
                for (int k = j - 1; w[k] == -1; k--)
                {
                    while (vis[nw]) --nw;
                    vis[nw] = 1;
                    w[k] = nw;
                }
            }
        }
    }
    for (int i = 0; i < n; i++)
    {
        ans.emplace_back(w[i]);
    }
    return ans;
}
