#include<bits/stdc++.h>
using namespace std;
const int N=1e4+7;
int n,k;
string s;
string ans;
bool ok;
inline void dfs(int x,string t)
{
	if(ok)return;
	if(!x)
	{
		int tot=0;
		int vis=0;
		int len=t.size();
		for(int i=0;i<len;i++)
		{
			string u="\0";
			for(int j=i;j<len;j++)
			{
				u+=t[j];
				if(u<s)
				{
					tot++;
				}
				if(u==s)
				{
					vis=1;
				}
			}
		}
		if(!vis||tot!=k)return;
		ok=1;
		ans=t;
		return;
	}
	dfs(x-1,t+'0');
	dfs(x-1,t+'1');
}
inline void solve(int Tid)
{
	cin>>n>>k>>s;
	if(Tid<=3)
	{
		ok=0;
		ans="Impossible";
		for(int i=n;i<=15;i++)
		{
			dfs(i,"\0");
			if(ok)
			{
				cout<<ans<<'\n';
				return;
			}
		}
		cout<<ans<<'\n';
		return;
	}
	if(Tid>=4&&Tid<=6)
	{
		ans=s;
		s=' '+s;
		for(int i=1;i<=n;i++)
			for(int j=i;j<=n;j++)
				k--;
		k++;
		if(k<0)
		{
			cout<<"Impossible\n";
			return;
		}
		int add=0;
		for(;;)
		{
			add++;
			ans.push_back('0');
			k=k-n+1;
			if(k<0)
			{
				add--;
				k=k+n-1;
				ans.pop_back();
				break;
			}
		}
		if(!k)cout<<ans<<'\n';
		else
		{
			string zans="no";
			for(int TT=0;TT<add;TT++)
			{
				string u=ans;
				int lk=k;
				for(int i=n-1;i>=1;i--)
				{
					while(k>=i*(i+1)/2)
					{
						u.push_back('1');
						for(int j=1;j<=i;j++)
							u.push_back('0');
						k=k-i*(i+1)/2;
					}
				}
				if(zans=="no"||u.size()<zans.size())
					zans=u;
				k=lk;
				k=k+n-1;
				ans.pop_back();
			}
			cout<<zans<<'\n';
		}
		return;
	}
	cout<<"Impossible\n";
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int Tid,T;
	cin>>Tid>>T;
	while(T--)solve(Tid);
}
