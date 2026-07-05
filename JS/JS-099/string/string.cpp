#include <bits/stdc++.h>
using namespace std;
int Subid,T,n,k;
string s,t;
bool check()
{
	int cnt=0,flag=0;
	for(int i=0;i<t.size();i++)
	{
		string nw="";
		for(int j=i;j<t.size();j++)
		{
			nw+=t[j];
			if(nw==s) flag=1;
			if(nw<s) ++cnt;
		}
	}
	return cnt==k&&flag;
}
void solve()
{
	cin>>n>>k>>s;
	for(int i=1;i<=15;i++)
	{
		for(int tot=0;tot<(1<<i);tot++)
		{
			t="";
			for(int j=0;j<i;j++)
				if((tot>>j)&1) t+='1';
				else t+='0';
			if(check())
			{
				cout<<t<<'\n';
				return ;
			}
		}
	}
	cout<<"Impossible\n";
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>Subid>>T;
	while(T--) solve();
	return 0;
}