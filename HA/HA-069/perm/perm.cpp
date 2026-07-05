// CHECK IO!!!!!!!
// CHECK IO!!!!!!!
// CHECK IO!!!!!!!
// MLE? ulimit -v
// -fsanitize
// -D_GLIBCXX_DEBUG
// array size
// seg tree <<2
// + MOD % MOD
// g++ -std=c++14 -O2 -Wall -Wshadow -o A A.cpp
// g++ -std=c++14 -O2 -Wall -Wshadow -fsanitize=address,undefined -D_GLIBCXX_DEBUG -o A A.cpp

#include "perm.h"
#include <bits/stdc++.h>

#define log(...) fprintf(stderr, __VA_ARGS__)

using namespace std;

void init(int c, int t)
{

}

const int N = 3e4 + 10;

int pm[N], sm[N];
bool vis[N];

vector<int> perm(int n)
{
    for (int i = 0; i < n; i++) vis[i] = false;
    int p0 = -1;
    for (int i = 0; i < n; i++)
    {
        if (i < n - 1) pm[i] = query(i + 1, n - 1);
        else pm[i] = 0;
        if (!pm[i]) 
        {
            p0 = i;
            for (int j = i; j < n; j++) pm[j] = 0;
            break;
        }
    }
    for (int i = n - 1; i > p0; i--)
    {
        sm[i] = query(0, i - 1);
    }
    for (int i = 0; i <= p0; i++) sm[i] = 0;
    vector<int> res(n, -1);
    for (int i = 0; i < n; i++)
        if (!i || pm[i] != pm[i - 1]) res[i] = pm[i];
    for (int i = n - 1; i >= 0; i--)
        if (i == n - 1 || sm[i] != sm[i + 1]) res[i] = sm[i];
    for (int x : res) 
        if (x != -1) vis[x] = true;
    for (int l = p0 - 1, r = p0 + 1, p = 0; ; )
    {
        while (vis[p]) p++;
        if (p >= n) break;
        while (l > 0 && res[l] != -1) l--;
        while (r < n - 1 && res[r] != -1) r++;
        // log("l = %d, r = %d, pm = %d, sm = %d, p = %d, res[l] = %d, res[r] = %d\n", l, r, pm[l], sm[r], p, res[l], res[r]);
        if (l >= 0 && res[l] == -1 && p > pm[l]) res[l] = p;
        else res[r] = p;
        vis[p] = true;
    }
    // log("res: "); for (int i = 0; i < n; i++) log("%d ", res[i]); log("\n");
    return res;
}
