#include <bits/stdc++.h>

using namespace std;

int n,K;
string str;

namespace Brute
{
	bool chk(string s)
	{
		int m=min(str.length(),s.length());
		for (int i=0;i<m;i++)
		{
			if (s[i]<str[i]) return true;
			if (s[i]>str[i]) return false;
		}
		return s.length()<str.length();
	}
	bool check(string s)
	{
		int m=s.length(); s=" "+s; bool fnd=false;
		for (int i=1;i<=m-n+1;i++) 
		{
			bool flag=true;
			for (int j=i;j<=i+n-1;j++) if(s[j]!=str[j-i]) { flag=false; break; }
			if (flag) { fnd=true; break; }
		}
		if (!fnd) return false;
		
		int cnt=0;
		for (int i=1;i<=m;i++)
		{
			for (int j=i;j<=m;j++)
			{
				string cur=s.substr(i,j-i+1);
				if (chk(cur)) cnt++;
			}
		}
		return cnt==K;
	}
	void work()
	{
		for (int len=1;len<=15;len++)
		{
			for (int S=0;S<(1<<len);S++)
			{
				string s=""; for (int i=0;i<len;i++) s+='0'+(S>>i&1);
				if (check(s)) 
				{
					cout << s << "\n";
					return;
				}
			}
		}
		cout << "Impossible\n";
	}
}

namespace Subtask0
{
	const int N=3010;
	int f[N];
	
	void work()
	{
		int m=max(n,K); 
		for (int i=1;i<=m;i++) f[i]=f[i-1]+min(i,n-1);
		if (f[n]>K) { cout << "Impossible\n"; return; }
		string ans="";
		for (;;)
		{
			int len;
			for (int i=1;i<=m;i++) 
			{
				if (f[i]<=K) len=i;
				else break;
			}
			for (int i=1;i<=len;i++) ans+='0';
			K-=f[len]; if (!K) break;
			ans+='1';
		}
		cout << ans << "\n";
	}
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int cid,T; cin >> cid >> T;
	while (T--) 
	{
		cin >> n >> K; cin >> str;
		if (cid<=3) Brute::work();
		else if (cid<=6) Subtask0::work();
		//Brute::work(); 
		//Subtask0::work();
	}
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

10
Impossible
0101
011100
001100

0 1
3 10
000

0000010

0 1
6 2000
000000

*/

