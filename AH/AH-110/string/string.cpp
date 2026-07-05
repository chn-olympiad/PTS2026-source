#include<bits/stdc++.h>
using namespace std;
long long c,t,n,k,mn,now[25],len,ans[25],s[25];
char tmp;
bool check()
{
	long long cnt=0,flag=0;
	for (int i=1;i<=len-n+1;i++)
	{
		long long ff=1;
		for (int j=i;j<=i+n-1;j++)
		{
			if (s[j-i+1]!=now[j])
			{
				ff=0;
				break;
			}
		}
		if (ff==1)
		{
			flag=1;
			break;
		}
	}
	if (flag==0) return 0;
	for (int i=1;i<=len;i++)
	{
		long long tt=0;
		for (int j=i;j<=len;j++)
		{
			if (now[j]>s[j-i+1]) cnt+=tt;
			if (now[j]==s[j-i+1])
			{
				if (j-i+1<n) cnt++;
				else cnt+=tt;
			}
			if (now[j]<s[j-i+1])
			{
				tt=1;
				cnt++;
			} 
		}
		if (cnt>k) return 0;
	}
	return cnt==k;
}
void dfs(long long w)
{
	len=w-1;	
	if (len>mn) return;
	if (check())
	{
		if (len<mn)
		{
			mn=len;
			for (int i=1;i<=len;i++)
			{
				ans[i]=now[i];
			}
		}
		return;
	}
	now[w]=0;
	dfs(w+1);
	now[w]=1;
	dfs(w+1);
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		memset(s,0,sizeof(s));
		for (int i=1;i<=n;i++)
		{
			cin>>tmp;
			s[i]=tmp-'0';
		}
		if (c>=1&&c<=3)
		{
			mn=16;
			memset(now,0,sizeof(now));
			memset(ans,0,sizeof(ans));
			dfs(1);
			if (mn==16)
			{
				cout<<"Impossible\n";
				continue;
			}
			for (int i=1;i<=mn;i++)
			{
				cout<<ans[i];
			}
			cout<<"\n";
		}
	}
	return 0;
}
