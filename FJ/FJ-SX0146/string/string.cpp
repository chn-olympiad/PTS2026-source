#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int kase;
const int N = 205;

int n,k; char c[N];
namespace solve1
{
    bool check(int len,int s)
    {
        string t,str = (c + 1); t.resize(len);
        for(int i = 1; i <= len; i++) t[i - 1] = (s >> (i - 1) & 1) + '0';
        bool flag = 0; int cnt = 0;
        for(int i = 0; i + n - 1 < t.size(); i++)
            if(t.substr(i,n) == str) flag = 1;
        for(int i = 0; i < t.size(); i++)
			for(int len = 1; len <= t.size() - i; len++)
				if(t.substr(i,len) < str) cnt++;
        //cout << str << " " << t << " " << cnt << "\n";
        return cnt == k && flag;
    }
    void print(int len,int s)
    {
        string t; t.resize(len);
        for(int i = 1; i <= len; i++) t[i - 1] = (s >> (i - 1) & 1) + '0';
        cout << t << "\n";
    }
    void solve()
    {
        for(int i = n; i <= 6; i++)
            for(int s = 0; s < (1 << i); s++)
                if(check(i,s)) { print(i,s); return; }
        cout << "Impossible\n";
    }
}
namespace solve2
{
    bool check() { bool flag = 1; for(int i = 1; i <= n; i++) flag &= (c[i] == '0'); return flag; }
    stack<int> st;
    void dfs(int k)
    {
		long long l = 1;
		while(l * (l + 1ll) / 2ll <= k) l++;
		l--;
		if(l * (l + 1ll) / 2ll == k)
		{
			ll t = l;
			while(t--) st.push(0);
			return;
		}
		else
		{
			ll t = l;
			while(t--) st.push(0);
			st.push(1);
			dfs(k - l * (l + 1ll) / 2ll);
		}
	}
    void solve()
    {
		long long l = n,v = (ll)(ll(n) - 2ll) * (ll(n) - 1ll) / 2ll;
		if(k < (ll)n * (n + 1ll) / 2ll - 1ll) { cout << "Impossible\n"; return; }
		while(l * (n - 1ll) - v < k) l++;
		if(l * (n - 1ll) - v == k)
		{
			for(int i = 1; i <= l; i++)
				cout << 0;
			cout << "\n";
		}
		else
		{
			stack<int> s2;
			for(int i = 1; i <= 3 && l; i++)
			{
				l--;
				for(int i = 1; i <= l; i++) st.push(0); st.push(1);
				dfs(k - (l * (n - 1ll) - v));
				if(i == 1 || st.size() < s2.size()) s2 = st;
				while(!st.empty()) st.pop();
			}
			while(!s2.empty()) cout << s2.top(),s2.pop(); cout << "\n";
		}
	}
}
namespace solve3
{
    bool check() { bool flag = 1; for(int i = 1; i <= n; i++) flag &= (c[i] == '1'); return flag; }
    void solve()
    {
        int cnt0 = 0,cnt1 = 0,cnt = n * (n - 1) / 2,len = n;
        while(cnt + len <= k) cnt += len,len++,cnt0++;
        if(cnt < k)
        {
            if(cnt0 == 0) { cout << "Impossible\n"; return; }
            cnt0--; len--; cnt -= len;
            int d = k - cnt; cnt1 = d - n;
        }
        if(cnt1)
        {
            cout << 0;
            for(int i = 1; i <= cnt1; i++)
                cout << 1;
        }
        for(int i = 1; i <= cnt0; i++) cout << 0; cout << (c + 1);
        cout << "\n";
    }
}
void solve()
{
    cin >> n >> k >> (c + 1);
    if(kase <= 3) solve1::solve();
    else if(solve2::check()) solve2::solve();
    else if(solve3::check()) solve3::solve();
    else cout << "Impossible\n";
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int T; cin >> kase >> T;
    while(T--) solve();
    return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

0 1
3 6
000
*/
