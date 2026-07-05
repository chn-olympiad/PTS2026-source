#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,k,mi;
bool flag;
string s,ans;
void dfs(string s1)
{
	if(s1.size()>15) return ;
	string now;
	int len=s1.size(),cnt=0,fl=0;
	for(int j=0;j<len;j++)
	{
		for(int k=j;k<len;k++)
		{
			now="";
			for(int x=j;x<=k;x++) now+=s1[x];	
//			cout<<now<<"\n";
			if(now==s) fl=1;
			else if(now<s) cnt++;
		} 
	}
	if(cnt==k&&fl)
	{
		if(len<mi) mi=len,ans=s1;
		flag=1;
	}
	dfs(s1+'0');
	dfs(s1+'1');
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		cin>>s; 
		if(c==0||c==1||c==2||c==3)
		{
			flag=0,mi=9e18;
			string x="";
			dfs(x);
			if(flag) cout<<ans<<"\n";
			else cout<<"Impossible\n";
		}
	}
	return 0;
} 
//Win@2026SX_Day1#AK!
//0 5
//1 1
//1
//1 1
//0
//3 9
//101
//4 17
//1100
//4 20
//1100
