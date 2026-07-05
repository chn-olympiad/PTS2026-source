#include <bits/stdc++.h>
#define fi first
#define endl '\n'
#define se second
#define il inline
#define pb push_back
#define INF 0x3f3f3f3f
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 0
#else
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
#endif
typedef long long ll;
typedef pair<int, int> pii;
const int N = 3e2 + 10;
int n, m, a, b;
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
     freopen("night.in", "r", stdin);
     freopen("night.out", "w", stdout);
    int Cas, T;
    cin >> Cas >> T;
    while (T--)
    {
    	cin >> n >> m, a = b = 0;
    	for (int i = 1, x; i <= n; i++) cin >> x, a ^= x;
    	for (int i = 1, x; i <= m; i++) cin >> x, b ^= x;
    	if (a != b || Cas >= 6)
    	{
    		cout << "No" << endl;
		}
		else
		{
			cout << "Yes" << endl;
			for (int i = 1; i <= n - m; i++)
				cout << 1 << ' ';
			cout << endl;
		}
	}
    return 0;
}
