#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
template<typename T>
void _db(T x) { cerr << " {" << x << "}"; }
template<typename T, typename ...args>
void _db(T x, args ...tmp) { _db(x), _db(tmp...); }
#define de(...) cerr << "(" << __LINE__ << ") " << #__VA_ARGS__ << " = ", _db(__VA_ARGS__), cerr << endl
#define endl '\n'
const int N = 3e4 + 5;
typedef long long ll;

int a[N], b[N], L[N], R[N];
vector<pair<int, int> > tmp[N];
vector<int> perm(int n)
{
    fill(a + 1, a + n + 1, 0);
    fill(b + 1, b + n + 1, 0);
    a[n] = b[1] = n;
    int endp = 0;
    for (int i = n - 1; i > 0; i--)
    {
        a[i] = query(0, i - 1);
        if (a[i] == 0)
        {
            endp = i + 1;
            break;
        }
    }
    for (int i = 2; i <= endp; i++)
    {
        b[i] = query(i - 1, n - 1);
    }
    fill(L, L + n + 1, 1);
    fill(R, R + n + 1, n);
    for (int i = 1, p = 0; i <= n; i++)
    {
        L[a[i]] = max(L[a[i]], i + 1);
        while (p < a[i])
        {
            R[p] = min(R[p], i);
            ++p;
        }
    }
    for (int i = n, p = 0; i > 0; i--)
    {
        R[b[i]] = min(R[b[i]], i - 1);
        while (p < b[i])
        {
            L[p] = max(L[p], i);
            ++p;
        }
    }
    set<int> st;
    tmp[0].clear();
    for (int i = 1; i <= n; i++)
        tmp[i].clear(), st.insert(i);
    for (int i = 0; i < n; i++)
        tmp[R[i]].push_back(make_pair(L[i], i));
    vector<int> res(n);
    for (int i = 1; i <= n; i++)
    {
        for (pair<int, int> v : tmp[i])
        {
            auto p = st.lower_bound(v.first);
            res[(*p) - 1] = v.second;
            st.erase(p);
        }
    }
    return res;
}

void init(int c, int t)
{

}