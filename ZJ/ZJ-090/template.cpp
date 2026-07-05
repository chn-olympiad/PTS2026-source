#include <bits/stdc++.h>
using namespace std;
template<typename T>
void _db(T x) { cerr << " {" << x << "}"; }
template<typename T, typename ...args>
void _db(T x, args ...tmp) { _db(x), _db(tmp...); }
#define de(...) cerr << "(" << __LINE__ << ") " << #__VA_ARGS__ << " =", _db(__VA_ARGS__), cerr << endl
#define endl '\n'
const int N = 5e3 + 5;
typedef long long ll;

void Main()
{

}

signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int TaskCnt = 1;
    cin >> TaskCnt;
    while (TaskCnt--)
        Main();
    return 0;
}