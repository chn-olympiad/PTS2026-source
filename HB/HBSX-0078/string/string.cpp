#include <bits/stdc++.h>
using namespace std;

const int N = 305,V=8;

int n,k;

string s1,s2,ans;

bool valid()
{
	// if(s2=="0101")
		// puts("V21");
	int cnt=0;
	if(s2.find(s1)==string::npos) return 0;
	for(int i=1;i<=s2.length();i++)
	{
		for(int j=i;j<=s2.length();j++)
		{
			if(s2.substr(i-1,j-(i-1))<s1)
			{
				// if(s2=="0101")
					// cout<<i<<' '<<j<<'\n';
				cnt++;
			}
		}
	}
	return cnt==k;
}

void dfs(int x)
{
	if(valid())
	{
		if(ans.empty() || s2.length()<ans.length())
			ans=s2;
		return;
	}
	if(x==16)
	{
		return;
	}
	s2.push_back('0');
	dfs(x+1);
	s2.pop_back();
	s2.push_back('1');
	dfs(x+1);
	s2.pop_back();
	return;
}

void solve()
{
	cin>>n>>k>>s1;
	dfs(1);
	if(ans.size())
		cout<<ans<<'\n';
	else
		cout<<"Impossible\n";
}

void init()
{
	s1.clear();
	s2.clear();
	ans.clear();
}

namespace luangao
{
	void init()
	{
		s1.clear();
		s2.clear();
		ans.clear();
	}
	void update()
	{
		int cnt=0;
		string tmp=s2;
		for(int i=1;i<=s2.length();i++)
		{
			for(int j=i;j<=s2.length();j++)
			{
				if(s2.substr(i-1,j-(i-1))<s1)
				{
					cnt++;
				}
			}
		}
		int yes1 = (s1.find("1")==string::npos?0:1);
		for(int zr=0;;zr++)
		{
			if(cnt==k)
			{
				if(ans.empty() || ans.length()>s2.length())
					ans=s2;
				s2=tmp;
				return;
			}
			if(cnt>k)
			{
				s2=tmp;
				return;
			}
			int newcnt = cnt + (yes1?s2.length()+1:n-1);
			s2='0'+s2;
			cnt=newcnt;
		}
	}
	void search2(int x)
	{
		if(x==V) return;
		update();
		s2.push_back('1');
		search2(x+1);
		s2.pop_back();
		s2.push_back('0');
		search2(x+1);
		s2.pop_back();
	}
	void search1(int x)
	{
		if(x==V) return;
		search2(1);
		s2='1'+s2;
		search1(x+1);
		s2.erase(0,1);
		s2='0'+s2;
		search1(x+1);
		s2.erase(0,1);
	}
	void solve()
	{
		cin>>n>>k>>s1;
		if(s1=="0")
		{
			if(k==0)
			{
				puts("0");
			}
			else
			{
				puts("Impossible");

			}
			return;
		}
		s2=s1;
		search1(1);
		if(ans.size())
			cout<<ans<<'\n';
		else
			cout<<"Impossible\n";
	}
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	if(c<=3)
	{
		while(T--)
		{
			init();
			solve();
		}	
	}
	else
	{
		while(T--)
		{
			luangao::init();
			luangao::solve();
		}
	}
	return 0;
}