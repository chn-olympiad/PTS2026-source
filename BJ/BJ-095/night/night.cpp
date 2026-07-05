#include<bits/stdc++.h>
#define rep(i, l, r) for(int i = (l), i##END = (r); i <= i##END; ++i)
#define per(i, l, r) for(int i = (l), i##END = (r); i >= i##END; --i)
using namespace std;
using ll = long long;
constexpr int N{255}, inf{0x3f3f3f3f};
int tid, T, n, m, a[N], b[N];
namespace A
{
    int Q[N << 5];
    bool chk(int* a, int l, int r)
    {
        rep(i, 1, m) if(b[i] != a[i + l - 1])
            return 0;
        return 1;
    }
    void main()
    {
        rep(s, 0, (1 << (n - m)) - 1)
        {
            int* q = Q + (N << 4), h = 1, t = 0;
            rep(i, 1, n)
                q[++t] = a[i];
            rep(i, 0, n - m - 1) if((s >> i) & 1)
            {
                int x = q[t], y = q[t - 1];
                ----t;
                q[--h] = x ^ y;
            }
            else
            {
                int x = q[h], y = q[h + 1];
                ++++h;
                q[++t] = x ^ y;
            }
            if(chk(q, h, t))
            {
                cout << "Yes\n";
                rep(i, 0, n - m - 1)
                    cout << 1 + ((s >> i) & 1) << ' ';
                cout << '\n';
                return;
            }
        }
        cout << "No\n";
    }
}
namespace B
{
	void main()
	{
		int x = 0;
        rep(i, 1, n)
            x ^= a[i];
        if(x != b[1])
            cout << "No\n";
        else
        {
            cout << "Yes\n";
            rep(i, 1, n - m)
                cout << "1 ";
            cout << '\n';
        }
	}
}
int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
    for(cin >> tid >> T; T--;)
    {
        cin >> n >> m;
        rep(i, 1, n)
            cin >> a[i];
        rep(i, 1, m)
            cin >> b[i];
        if(m == 1)
            B::main();
		else if(n <= 16)
			A::main();
        else
        {
            cout << "No\n";
        }
    }
    return 0;
}
/*
0 1
5
1 2
1 3
1 4
2 5
*/