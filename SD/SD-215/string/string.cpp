#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read()
{
	int s = 0, w = 1;char ch = getchar();
	while(!isdigit(ch)){if(ch == '-'){w = -1;}ch = getchar();}
	while(isdigit(ch)) s = s * 10 + ch - 48, ch = getchar();
	return s * w;
}
int oc, T;
int n, k, cnt, Cnt;
bool ans;
string Ans;
string s, l, r, ct;
inline bool check(string S)
{
	Cnt = 0;
	for(int i = 0;i < cnt;++ i)
	{
		ct = "";
		for(int j = i;j < cnt;++ j)
		{
			ct += S[j];
			if(ct < s) ++ Cnt;
			else break;
			if(Cnt > k) return 0;
		}
	}
	if(Cnt == k)
	{
		if(!ans) Ans = S;
		else if(S.length() < Ans.length()) Ans = S;
		return ans = 1;
	}
	return 0;
}
inline void dfs(int op)
{
	if(op == 0)
	{
		dfs(1);
		++ cnt;
		l += '0';
		check(l + s);
		if(cnt <= 15) dfs(0), dfs(1);
		l[l.length() - 1] = '1';
		check(l + s);
		if(cnt <= 15) dfs(0), dfs(1);
		l.pop_back();
		-- cnt;
	}
	else
	{
		++ cnt;
		r += '0';
		check(l + s + r);
		if(cnt <= 15) dfs(1);
		r[r.length() - 1] = '1';
		check(l + s + r);
		if(cnt <= 15) dfs(1);
		r.pop_back();
		-- cnt;
	}
}
inline void solve1()
{
	cnt = n, ans = 0;
	l = r = "";
	dfs(0);
	if(!ans) puts("Impossible");
	else cout << Ans << '\n';
}
int N, Cn, NN1;
inline void solve2()
{
	N = n * (n + 1);
	N >>= 1;
	-- N;
	if(k < N) return (void)puts("Impossible");
	if(k == N) return (void)(cout << s << '\n');
	N = k - N;
	while(N >= (n - 1) * 2) s += '0', N -= n - 1;
	Ans = s;
	NN1 = N;
	N -= n - 1, s += '0';
	while(N)
	{
		s += '1';
		for(int i = n;i >= 1;-- i)
		{
			Cn = i * (i + 1);
			Cn >>= 1;
			if(Cn <= N)
			{
				for(int j = 1;j <= i;++ j) s += '0';
				N -= Cn;
				break;
			}
		}
	}
	N = NN1;
	while(N)
	{
		Ans += '1';
		for(int i = n;i >= 1;-- i)
		{
			Cn = i * (i + 1);
			Cn >>= 1;
			if(Cn <= N)
			{
				for(int j = 1;j <= i;++ j) Ans += '0';
				N -= Cn;
				break;
			}
		}
	}
	if(s.length() < Ans.length()) cout << s << '\n';
	else cout << Ans << '\n';
}
inline void solve3()
{
	N = n * (n + 1);
	N >>= 1;
	-- N;
	if(k < N) return (void)puts("Impossible");
	if(k == N) return (void)(cout << s << '\n');
	N = k - N;
	Cn = 0;
	for(int i = 2;i <= 84;i += 2)
	{
		Cn += n * 2 + (i - 2) * 2 + 3;
		if(Cn < N) continue;
		if(Cn - N <= i)
		{
			for(int j = 1;j <= i - Cn + N;++ j) putchar(48);
			cout << s;
			for(int j = 1;j <= Cn - N;++ j) putchar(48);
			putchar(10);
			return;
		}
	}
	puts("Impossible");
}
inline void solve()
{
	n = read(), k = read();
	cin >> s;
	if(oc <= 3) return (void)solve1();
	else if(oc <= 6) return (void)solve2();
	else if(oc <= 9) return (void)solve3();
	else puts("Impossible");
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	oc = read(), T = read();
	while(T --) solve();
	return 0;
}
