#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
    vector<int> p(n, -1);
    // // first: find 0
    // int pos0 = n - 1;
    // {
    //     int l = 0, r = n - 1;
    //     while (l <= r)
    //     {
    //         int mid = l + r >> 1;
    //         if (query(0, mid) > 0)
    //             r = (pos0 = mid) - 1;
    //         else
    //             l = mid + 1;
    //     }
    // }
    // p[pos0] = 0;

    // ask p[0]
    {
        p[0] = query(1, n - 1);
    }
    // ask p[n-1]
    {
        p[n - 1] = query(0, n - 2);
    }
    // cerr << "ok\n";
    // get stack L
    int pos0 = n - 1;
    vector<int> vis(n);
    vector<int> pos(n, -1);
    vis[p[0]] = vis[p[n - 1]] = 1;
    pos[p[0]] = 0;
    pos[p[n - 1]] = n - 1;
    if (p[0] != 0)
    {
        int lst = p[0];
        for (int i = 1; i < n - 1; i++)
        {
            int op = query(i + 1, n - 1);
            if (op < lst)
            {
                lst = op;
                p[i] = op;
                vis[op] = 1;
                pos[op] = i;
                if (!op)
                {
                    pos0 = i;
                    break;
                }
            }
        }
    }
    else
    {
        pos0 = 0;
    }
    // cerr << "okL\n";
    // get stack R
    int lst = p[n - 1];
    for (int i = n - 2; i > pos0; i--)
    {
        int op = query(0, i - 1);
        if (op < lst)
        {
            lst = op;
            p[i] = op;
            vis[op] = 1;
            pos[op] = i;
        }
    }
    // cerr << "okR\n";
    // for (int i = 0; i < n; i++)
    //     cerr << p[i] << ' ';
    // cout << '\n';
    int l = pos0;
    int r = pos0;
    int tmp = 0;
    auto get = [&]()
    {
        while (vis[tmp])
            tmp++;
        return tmp++;
    };
    int m = 0;
    while (l != 0 || r != n - 1)
    {
        int lst = m;
        m++;
        while (!vis[m])
            m++;
        int k = pos[m];
        if (k < l)
        {
            for (int i = k + 1; i < l; i++)
                p[i] = get();
            l = k;
        }
        else
        {
            for (int i = r + 1; i < k; i++)
                p[i] = get();
            r = k;
        }
    }
    // for (int i = 0; i < n; i++)
    //     cerr << p[i] << ' ';
    // cout << '\n';
    return p;
}
/*
g++ grader_perm.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
./perm < perm1.in
./perm < perm2.in

com gen_perm
./gen_perm > perm.in && ./perm < perm.in
./perm < perm.in
*/