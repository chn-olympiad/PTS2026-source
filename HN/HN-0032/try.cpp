#include<bits/stdc++.h>
using namespace std;
using ld = long double;
using ll = long long;
const ll modp = 998244353;
const int maxn = 5000 + 10;
int c, t;
int n, tsize[maxn + 1];
vector<int>g[maxn + 1];
ld l[maxn + 1], ans, npcl[maxn + 1]; // pcl v 父亲不选择 v 为重儿子的概率
template<class T>
T mysqr(const T &x){return x * x;}
ll inv(ll x)
{
    ll res = 1, p = modp - 2;
    while(p)
    {
        if(p & 1)(res *= x) %= modp;
        (x *= x) %= modp;
        p >>= 1;
    }
    return res;
}
int main()
{
    cout << (1 + 3 * inv(4) % modp * 2 % modp +5 * 4 *inv(9) % modp + 2 *5 *inv(9) % modp)% modp;
    return 0;
}