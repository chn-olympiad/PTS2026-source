#include <bits/stdc++.h>
using namespace std;
const int N=33;
int c,e,n,k,cnt=1e9;
string s,ans,q;
char t[N];
int check(int now)
{
	if (now<s.size()) return 0;
	int flag=0;
	for (int i=0;i<=now-s.size();i++)
	{
		int f=1;
		for (int j=i;j<=i+s.size()-1;j++)
		{
			if (t[j]!=s[j-i])
			{
				f=0;
				break;
			}
		}
		if (f)
		{
			flag=1;
			break;
		}
	}
	if (!flag) return 0;
	int ret=0;
	for (int l=0;l<now;l++)
	{
		for (int r=l;r<now;r++)
		{
			q.clear();
			for (int i=l;i<=r;i++) q+=t[i];
			int f=2,len=min(s.size(),q.size());
			for (int i=0;i<len;i++)
			{
				if (s[i]<q[i])
				{
					f=0;
					break;
				}
				if (q[i]<s[i])
				{
					f=1;
					break;
				}
			}
			if (f==1 || (f==2 && q.size()<s.size())) ret++;
		}
	}
	return (ret==k);
}
void dfs(int now)
{
	if (now==16) return ;
	if (check(now))
	{
		if (now<cnt)
		{
			cnt=now;ans.clear();
			for (int i=0;i<now;i++) ans+=t[i];
			return ;
		}
	}
	t[now]='0';
	dfs(now+1);
	t[now]='1';
	dfs(now+1);
}
void solve1()
{
	ans.clear(),cnt=1e9;
	dfs(0);
	if (cnt==1e9) cout<<"Impossible"<<endl;
	else cout<<ans<<endl;
}
void solve2()
{
	
}
void solve3()
{
	
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>c>>e;
	while (e--)
	{
		cin>>n>>k>>s;
		if (1<=c && c<=3) solve1();
		else if (4<=c && c<=6) solve2();
		else if (7<=c && c<=9) solve3();
	}
	return 0;
} 
