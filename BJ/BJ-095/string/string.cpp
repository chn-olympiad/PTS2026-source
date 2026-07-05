#include<bits/stdc++.h>
#define rep(i, l, r) for(int i = (l), i##END = (r); i <= i##END; ++i)
#define per(i, l, r) for(int i = (l), i##END = (r); i >= i##END; --i)
using namespace std;
using ll = long long;
constexpr int N{205}, K{3005}, inf{0x3f3f3f3f};
int tid, T, n, k;
string s;
namespace A
{
    string ans, t;
    bool chk(const string& t, int l, int r)
    {
        rep(i, 1, min(r - l + 1, n)) if(t[l + i - 1] != s[i - 1])
            return t[l + i - 1] < s[i - 1];
        return r - l + 1 < n;
    }
    void main()
    {
        ans.clear();
        rep(L, 0, 15 - n) rep(R, 0, 15 - n - L)
        {
            rep(l, 0, (1 << L) - 1) rep(r, 0, (1 << R) - 1)
            {
                string t = s;
                rep(i, 0, L - 1)
                    t = char('0' + ((l >> i) & 1)) + t;
                rep(i, 0, R - 1)
                    t += char('0' + ((r >> i) & 1));
                int cnt = 0;
                rep(x, 0, t.size() - 1) rep(y, x, t.size() - 1)
                    cnt += chk(t, x, y);
                if(cnt == k && (ans.empty() || t.size() < ans.size()))
                    ans = t;
            }
        }
        if(ans.empty())
            ans = "Impossible";
        cout << ans << '\n';
    }
}
namespace B
{
	pair<int, int> dp[K];
	bool chk()
	{
		for(char c : s) if(c == '1')
    		return 0;
	    return 1;
	}
	void st(int i, int j, int w) // j -> i
	{
		dp[i] = min(dp[i], make_pair(dp[j].first + w, j));
	}
	void dfs(int i)
	{
		if(!i)
			return;
		dfs(dp[i].second);
		int x = i - dp[i].second, y = dp[i].first - dp[dp[i].second].first;
		if(x == n - 1 && y == 1)
			s = '0' + s;
		else
		{
			assert(x==y*(y-1)/2);
			s += '1';
			rep(j, 1, y - 1)
				s += '0';
		}
	}
	void main()
	{
		k -= n * (n + 1) / 2 - 1;
		if(k < 0)
		{
			cout << "Impossible\n";
			return;
		}
		rep(i, 1, k)
			dp[i] = {inf, 0};
		dp[0] = {0, 0};
		rep(i, n - 1, k)
			st(i, i - (n - 1), 1);
		rep(i, 1, n - 1) rep(j, i * (i + 1) / 2, k)
			st(j, j - i * (i + 1) / 2, i + 1);
		if(dp[k].first == inf)
			cout << "Impossible\n";
		else
		{
			dfs(k);//cout<<s.size()<<' '<<dp[k].first+n<<',';
			cout << s << '\n';
		}
	}
}
int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
    for(cin >> tid >> T; T--;)
    {
        cin >> n >> k >> s;
		if(n <= 15)
			A::main();
        else if(B::chk())
            B::main();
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