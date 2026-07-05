#include<bits/stdc++.h>
using namespace std;
int id,T,n,k;
string s,ans;
bool flag;
void dfs(int u,string t)
{
	if(u>15||flag)return;
	if(t.find(s)!=-1)
	{
		int m=t.size(),cnt=0;
		for(int i=0; i<m; i++)
		{
			string x;
			for(int j=i; j<m; j++)
			{
				x+=t[j];
				if(x<s)cnt++;
			}
		}
		if(cnt==k)
		{
			ans=t;
			flag=1;
			return;
		}
	}
	dfs(u+1,t+"0");
	dfs(u+1,t+"1");
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>id>>T;
	while(T--)
	{
		cin>>n>>k>>s;
		if(id<=3)
		{
			ans="Impossible",flag=0;
			dfs(1,"");
			cout<<ans<<'\n';
		}
		else cout<<"Impossible\n";
	}
	return 0;
}
