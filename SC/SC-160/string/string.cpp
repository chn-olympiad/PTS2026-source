#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,ans=1e9;
string s,a,ans1;
void dfs()
{
	if(a.size()>ans||a.size()>15) return;
	if(a.find(s)!=a.npos)
	{
		int cnt=0;
		for(int i=0;i<a.size();i++)
		{
			string q="";
			for(int j=i;j<a.size();j++)
			{
				q+=a[j];
				if(q<s) cnt++;
				else break;
			}
		}
//		cout<<a<<" "<<cnt<<"\n";
		if(cnt==k&&ans>a.size())
		{
			ans=a.size();
			ans1=a;
			return;
		}
	}
	a+='0';
	dfs();
	a.erase(a.size()-1,1);
	a+='1';
	dfs();
	a.erase(a.size()-1,1);
}
void solve()
{
	ans1="";
	a="";
	ans=1e9;
	cin>>n>>k;
	cin>>s;
	if(c<=3)
	{
		dfs();
		if(ans==1e9) cout<<"Impossible\n";
		else cout<<ans1<<"\n";
	}
	else if(c<=6)
	{
		if((s.size()+1)*s.size()/2-1!=k) cout<<"Impossible\n";
		else cout<<s<<"\n";
	}
	else cout<<"Impossible\n";
}
int main()
{
//	ios::sync_with_stdio(0);
//	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}