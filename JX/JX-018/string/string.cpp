#include<bits/stdc++.h>
using namespace std;
int n,k,len,depth;
string s,ans;
bool check()
{
	bool flot=0;
	int sum=0;
	string ss;
	for(int i=0;i<depth;i++)
	{
		ss="";
		for(int j=i;j<depth;j++)
		{
			ss+=ans[j];
			if(ss<s) sum++;
			if(ss==s) flot=1;
		}
	}
	if(flot==1&&sum==k) return 1;
	return 0;
}
bool dfs(int k)
{
	if(k==depth)
	{
		if(check())
		{
			for(int i=0;i<k;i++) cout<<ans[i];
			cout<<'\n';
			return 1;
		}
		return 0;
	}
	ans[k]='0';
	if(dfs(k+1)) return 1;
	ans[k]='1';
	if(dfs(k+1)) return 1;
	return 0;
}
void solve()
{
	cin>>n>>k>>s;
	len=s.length();
	depth=len;
	for(;depth<=15;depth++)
	{
		if(dfs(0))
		{
			return ;
		}
	}
	cout<<"Impossible\n";
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
