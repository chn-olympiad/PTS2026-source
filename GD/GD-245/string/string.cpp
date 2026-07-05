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
const int N = 2e2 + 10;
int n, k;
string s;
string calc(int n, int k, string s)
{
	while (n)
	{
		while (k >= n * (n + 1) / 2)
		{
			s += '1';
			for (int i = 1; i <= n; i++) s += '0';
			k -= n * (n + 1) / 2;
		}
		n--;
	}
	return s;
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
     freopen("string.in", "r", stdin);
     freopen("string.out", "w", stdout);
    int Cas, T;
    cin >> Cas >> T;
    while (T--)
    {
    	cin >> n >> k >> s;
    	if (4 <= Cas && Cas <= 6)
    	{
    		if (n == 1 && k > 0)
    		{
    			cout << "Impossible" << endl;
    			continue;
			}
			k -= n * (n + 1) / 2 - 1;
    		if (k < 0)
    		{
    			cout << "Impossible" << endl;
    			continue;
			}
			n--;
			while (k >= n * (n + 1) / 2) s += '0', k -= n;
			string res = calc(n, k, s);
			while (k >= n)
			{
				string x =  calc(n, k -= n, s += '0');
				if (res.size() > x.size()) res = x;
			}
			cout << res << endl;
		}
		else if (7 <= Cas && Cas <= 9)
		{
			
		}
	}
    return 0;
}
