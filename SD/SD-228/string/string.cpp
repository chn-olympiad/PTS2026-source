#include <bits/stdc++.h>
using namespace std;
#define int long long
int c, t, n, k;
string s;
int cnt(int l, int n)
{
	if(l >= n) return (l-n)*(n-1)+n*(n-1)/2+n-1;
	return l*(l+1)/2;
}
bool cmp(string A, int l, int r, string B)
{
	for(int i = l; i <= r; i++)
	{
		if(A[i] > B[i-l]) return 0;
		if(A[i] < B[i-l]) return 1;
	}
	return (r-l+1 < B.length()); 
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	if(c <= 3)
	{
		while(t--)
		{
			cin >> n >> k >> s;
			bool b = 0;
			for(int len = 0; n + len <= 15; len++)
			{
				bool d = 1;
				for(int r = 0; r <= len; r++)
				{
					int l = len-r;
					for(int ml = 0; ml < (1<<l); ml++)
					{
						for(int mr = 0; mr < (1<<r); mr++)
						{
							string s2;
							for(int i = 0; i < l; i++)
								s2 += char(bool(ml&(1<<i))+'0');
							s2 += s;
							for(int i = 0; i < r; i++)
								s2 += char(bool(mr&(1<<i))+'0');
//							if(s == "1100" && !r)
//							{
//								cout << "E";
//							}
//							s2 = "011100";
							int n2 = s2.length(), cnt = 0;
							for(int i = 0; i < n2; i++)
								for(int j = i; j < n2; j++)
								{
									if(cmp(s2, i, j, s))
										cnt++;
									else break; 
								}
							if(cnt < k) 
							{
								d = 0;
							}
							if(cnt == k)
							{
								cout << s2  << '\n';
								b = 1;
								break;
							}
						}
						if(b) break;
					}
					if(b) break;
				}
				if(b || d) break;
			}
			if(!b) 
				cout << "Impossible\n";
		}
		return 0;
	}
	if(c == 4 || c == 5 || c == 6)
	{
		while(t--)
		{
			cin >> n >> k >> s;
			if(k < cnt(n, n))
			{
				cout << "Impossible\n";
				continue;
			}
			int l = n, k2 = k;
			bool b = 0;
			string ans, ans2;
			while(k2)
			{
				if(k2 == cnt(l, n))
				{
					for(int i = 1; i <= l; i++)
						ans += '0';
//					cout << "?\n\n";
					break;
				}
				if(k2 < cnt(l, n))
				{
					for(int i = 1; i < l; i++)
						ans += '0';
					ans += '1';
					k2 -= cnt(l-1, n);
					l = 1;
//					cout << '?' << k << "Debug!";
				}
				else l++;
			}
			for(int j = 1; j <= 10; j++)
			{ 
			k2  = k;
			ans2.clear();
			b = 0;
			while(k2)
			{
				if(k2 == cnt(l, n))
				{
					for(int i = 1; i <= l; i++)
						ans2 += '0';
//					cout << "?\n\n";
					break;
				}
				if(k2 < cnt(l, n))
				{
					if(!b && l-j >= n)
					{
						b = 1;
						l-=j;
					}
					for(int i = 1; i < l; i++)
						ans2 += '0';
					ans2 += '1';
					k2 -= cnt(l-1, n);
					l = 1;
//					cout << '?' << k << "Debug!";
				}
				else l++;
			}
			if(ans.length() > ans2.length()) ans = ans2;
			}
			cout << ans << '\n';
		}
		return 0;
	}
	while(t--)
	{
		cout << "Impossible\n"; 
	 } 
	return 0;
}

