#include<bits/stdc++.h>
using namespace std;
#define int long long
void solve(int c)
{
	int n,k;
	string s,an;
	cin>>n>>k>>s;
	if(c>=4&&c<=6)
	{
		long long ans=(n-1)*(n+2)/2;
		if(ans>k)
		{
			cout<<"Impossible\n";
			return;
		}
		an=s;
		while(1)
		{
			an+='0';
			ans+=n-1;
			cout<<ans<<"\n";
			if(ans==k)
			{
				cout<<an<<"\n";
				return;
			}
			if(ans>k)
			{
				an.pop_back();
				ans-=n-1;
				cout<<ans<<"\n";
				break;
			}
		}
		int now=0;
		while(1)
		{
			an+='1';
			while(1)
			{
				an+='0';
				now++;
				ans+=now;
				cout<<ans<<"\n";
				if(ans==k)
				{
					cout<<an<<"\n";
					return;
				}
				if(ans>k)
				{
					ans-=now;
					cout<<ans<<"\n";
					now=0;
					an.pop_back();
					break;
				}
			}
		}
	}
	cout<<"Impossible\n";
}
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;cin>>c>>T;while(T--)solve(c);
	return 0;
}
