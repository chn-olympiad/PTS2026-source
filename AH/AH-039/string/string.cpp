#include <bits/stdc++.h>
using namespace std;
const int INF = 1e8;
int n, k, c, dp[3010], f[3010][2];
string S;
string strcut(string &s,int bg,int ed)
{
	string res = "";
	for(int i=bg;i<=ed;i++)
		res += s[i];
	return res;
}
int solve(string s)
{
	int res = 0, sz = s.size();
	for(int i=0;i<sz;i++)
		for(int j=i;j<sz;j++)
			if(strcut(s,i,j)<S)
				res++;
	return res;
}
bool check(string s)
{
	int sz = s.size();
	for(int i=0;i+n-1<sz;i++)
		if(strcut(s,i,i+n-1)==S)
			return true;
	return false;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>k>>S;
		if(c<=3)
		{
			int ans = 5000;
			string ans_s;
			for(int i=n;i<=15;i++)
			{
				bool f = 1;
				string t = "";
				for(int j=1;j<=i;j++)
					t += "0";
				for(int j=0;j<(1<<i);j++)
				{
					for(int k=0;k<i;k++)
					{
						if(j&(1<<k))
							t[k] = '1';
						else
							t[k] = '0';
					}
					if(check(t))
					{
						int res = solve(t);
						if(res<k) f = 0;
						else if(res==k)
						{
							ans = i, ans_s = t;
							break;
						}
					}	
				}
				if(f) break;
				if(ans!=5000) break;
			}
			if(ans==5000) cout<<"Impossible"<<endl;
			else cout<<ans_s<<endl;
		}
		else if(c<=6)
		{
			int res = solve(S);
			if(res>k) cout<<"Impossible"<<endl;
			else
			{
				res = k-res;
				for(int i=1;i<=res;i++)
					dp[i] = INF;
				int sum = 0;
				for(int i=1;sum<=res && i<n-1;i++)
				{
					sum += i;
					for(int j=sum;j<=res;j++)
					{
						if(dp[j]>dp[j-sum]+i+1)
						{
							dp[j] = dp[j-sum]+i+1;
							f[j][0] = j-sum;
							f[j][1] = i;
						}
					}
				}
				for(int j=n-1;j<=res;j++)
				{
					if(dp[j]>dp[j-(n-1)]+1)
					{
						dp[j] = dp[j-(n-1)]+1;
						f[j][0] = j-(n-1);
						f[j][1] = 0;
					}
				}
				while(res)
				{
					//cout<<res<<endl;
					if(f[res][1]==0)
						S += '0';
					else
					{
						S += '1';
						for(int i=0;i<f[res][1];i++)
							S += '0';
					}
					res = f[res][0];
				}
				cout<<S<<endl;
			}
		}
		else
			cout<<"Impossible"<<endl;
	}
	return 0;
}
