#include<bits/stdc++.h>
using namespace std;
int c,T,n,k,dep;
string s,ans;
bool flag;
bool check(string now)
{
	int cnt=0;
	bool vis=false;
	for(int i=0;i<dep;i++)
	{
		string t="";
		for(int j=i;j<dep;j++)
		{
			t=t+now[j];
			if(t<s)
				cnt++;
			if(t==s)
				vis=true;
		}
	}
	return (vis && (cnt==k));
}
void dfs(int t,string now)
{
	if(flag)
		return;
	if(t>=dep)
	{
		if(check(now))
		{
			ans=now;
			flag=true;
		}
		return;
	}
	dfs(t+1,now+"0");
	dfs(t+1,now+"1");
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>k>>s;
		flag=false;
		for(dep=n;dep<=15;dep++)
		{
			dfs(0,"");
			if(flag)
			{
				cout<<ans<<"\n";
				break;
			}
		}
		if(!flag)
			cout<<"Impossible\n";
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
*/
