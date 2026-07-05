#include<bits/stdc++.h>
using namespace std;
bool cmp(string a,string b)
{
	return a<b;
}
bool check(int k,string s,string p,int len)
{
	int ans=0,flag=0;
	for(int l=0;l<p.size();l++)
		for(int r=l;r<p.size();r++)
		{
			if(cmp(p.substr(l,r),s))
				ans++;
			if(p.substr(l,r)==s) flag=1;
		}
	return (ans==k&&flag);
}
bool cheke(int n,int k,string s,int len)
{
	string p="",ed="0";
	for(int i=0;i<=len;i++) p.push_back('0');
		// cout<<ed<<'\n';
	int x=1<<len;
	// cout<<x<<'\n';
	for(;x--;)
	{
		if(check(k,s,p,len))
		{
			for(int i=1;i<=len;i++) cout<<p[i];
			cout<<'\n';
			return 1;
		}
		// cout<<p<<'\n';
		for(int j=len;j>=1;j--)
			if(p[j]=='0')
			{
				p[j]='1';
				break;
			}
			else p[j]='0';
	}
	return 0;
}
void Main()
{
	int n,k;string s;
	cin>>n>>k>>s;
	int flag=0;
	for(int i=n+1;i<=15;i++)
	{
		if(cheke(n,k,s,i))
			{
				flag=1;
				break;
			}
	}
	if(!flag)cout<<"Impossible\n";
	return ;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--) Main();
	return 0;
}