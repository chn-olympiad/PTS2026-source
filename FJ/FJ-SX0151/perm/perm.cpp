#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> PII;

int op, N;
unordered_map<int, int> st;

void init(int c, int t)
{
    op = c;
}

int get(int l, int r)
{
    int now = l * N + r;
    if (st.count(now)) return st[now];
    return st[now] = query(l, r);
}

vector<int> perm(int n)
{
    N = n;
    // cout << n << endl;
    vector<int> res; res.resize(n); st.clear();
    for (int i = 0; i < n; i ++ ) res[i] = -1;
    int l = 0, r = n - 1;
    while (l < r)
    {
        int mid = l + r >> 1;
        if (get(l, mid) > 0) r = mid;
        else l = mid + 1;
    }
    // cout << n << endl;
    res[l] = 0; queue<int> q;
    for (int i = 1; i < n; i ++ )
    {
        // cout << "a " << i << endl;
        int t = get(0, r);
        // cout << "a2 " << i << endl;
        if (t == i)
        {
            int le = r + 1, ri = n - 1;
            while (le < ri)
            {
                int mid = le + ri >> 1;
                if (get(l, mid) <= i) le = mid + 1;
                else ri = mid;
            }
            res[le] = i;
            for (int j = r + 1; j < le; j ++ ) q.push(j);
            int now = get(l, le);
            for (int j = i + 1; j < now; j ++ ) res[q.front()] = j, q.pop();
            r = le, i = now - 1;
        }
        else
        {
            // cout << "a3 " << i << endl;
            int le = 0, ri = l - 1;
            while (le < ri)
            {
                int mid = le + ri + 1 >> 1;
                if (get(mid, r) <= i) ri = mid - 1;
                else le = mid;
                // cout << "aaa " << le << ' ' << ri << ' ' << mid << ' ' << r << ' ' << get(mid, r) << ' ' << i << endl;
            }
            res[le] = i;
            for (int j = le + 1; j < l; j ++ ) q.push(j);
            int now = get(le, r);
            // cout << le << ' ' << now << ' ' << r << endl;
            for (int j = i + 1; j < now; j ++ ) res[q.front()] = j, q.pop();
            l = le, i = now - 1;
        }
        // cout << "b " << i << endl;
        // for (int j : res) printf("%d ", j); putchar('\n');
    }
    // for (int i : res) printf("%d ", i); putchar('\n');
    return res;
}