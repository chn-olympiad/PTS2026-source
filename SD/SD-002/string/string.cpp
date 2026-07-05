#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
int c,T,n,k;
string s,t,h;
void solve()
{
	cin>>n>>k>>s;
	bool flag=false;
	for(int len=n;len<=15;len++)
	{
		for(int state=0;state<(1<<len);state++)
		{
			flag=false;
			int cnt=0;
			t="";
			for(int i=0;i<len;i++) 
			{
				if(state&(1<<i)) t=t+'1';
				else t=t+'0';
			}
			for(int i=0;i<len;i++)
			{
				h="";
				for(int j=i;j<len;j++)
				{
					h=h+t[j];
					if(h<s) cnt++;
					if(h==s) flag=true;
				}
			}
			if(flag&&cnt==k)
			{
				cout<<t<<endl;
				return;
			}
		}
	} 
	cout<<"Impossible"<<endl;
	return;
}
void solve2()
{
	cin>>n>>k>>s;
	if((n-1)*(n+2)/2>k)
	{
		cout<<"Impossible"<<endl;
		return;
	}
	int cnt=0,ans=0;
	while(ans<k)
	{
		int t=min(cnt+1,n-1);
		if(ans+t<=k)
		{
			ans+=t;
			cout<<0;
			cnt++;
		}
		else
		{
			cout<<1;
			cnt=0;
		}
	}
	cout<<endl;
	return;
} 
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	c=3;
	while(T--)
	{
		if(c>=3&&c<=6) solve2();
		else solve();
	}
	return 0;
}
