#include<bits/stdc++.h>
using namespace std;
const int N=210;
int c,t,n,k;
string s,ans;
void solve1()
{
	string ans="";
	for(int i=1;i<n;i++)
		ans+='0';
	for(int i=n;i<=15;i++)
	{
		ans+='0';
		for(int wow=1;wow<=(1<<i);wow++)
		{
			if(ans.find(s)!=-1)
			{
				int cnt=0;
				for(int j=0;j<i;j++)
					for(int k=1;j+k-1<i;k++)
						cnt+=ans.substr(j,k)<s;
				if(cnt==k)
				{
					cout<<ans<<endl;
					return ;
				}
			}
			for(int j=0;j<i;j++)
				if(ans[j]=='1')ans[j]='0';
				else
				{
					ans[j]='1';
					break;
				}
		}
	}
	return puts("Impossible"),void();
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		cin>>s;
		if(c<=3)
		{
			solve1();
			continue;
		}
	}
	return 0;
}

