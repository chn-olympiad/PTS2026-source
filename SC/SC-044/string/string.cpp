#include<bits/stdc++.h>
using namespace std;
const int N=205;
int n,k;
string s;
string t;
int ck()
{
	bool flag=false;
	if(t=="10") flag=true;
	int res=0,m=t.size();
	for(int i=0;i<m;i++)
	{
		for(int j=i,l=0;j<m&&j-i+1<=n;j++,l++)
		{
			if(t[j]=='1'&&s[l]=='0') break;
			if(t[j]=='0'&&s[l]=='1')
			{
				res+=(m-j);
				break;
			}
			if(j-i+1==n) break;
			res++;
		}
		if(flag) cout<<res<<' ';
		if(res>k) return k+1;
	}
	return res;
}
bool check()
{
//	cout<<t<<' '<<s<<' ';
	for(int i=0;i<t.size();i++)
	{
		if(i+n-1>=t.size()) break;
		bool flag=true;
		for(int j=0;j<n;j++)
			if(t[j+i]!=s[j])
			{
				flag=false;
				break;
			}
//		cout<<flag<<' '<<i<<'\n';
		if(flag) return true;
	}
	return false;
}
void solve()
{
	cin>>n>>k;
	cin>>s;
	for(int len=n+1;len<=15;len++)
	{
		for(int S=0,res=0;S<(1<<len);S++)
		{
			t="";
			for(int i=0;i<len;i++) t+=((S&(1<<i))?'1':'0');
//			cout<<t<<' '<<S<<' '<<len<<'\n';
			if(!check()) continue;
			res=ck();
//			if(len==2&&S==1) cout<<res<<'\n';
			if(res==k) return cout<<t<<'\n',void();
		}
	}
	cout<<"Impossible\n";
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T=1;cin>>T>>T;
	while(T--) solve();
	return 0;
}