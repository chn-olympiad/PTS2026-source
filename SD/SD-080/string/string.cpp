#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
bool a[205],b[205];
string s;
bool flag=0;
string ans;
void dfs(int x,int l)
{
	if(flag) return ;
	if(x>l)
	{
		bool op=0;
		for(int i=1;i+n-1<=l;i++){
			bool f=0;
			for(int j=i;j<=i+n-1;j++)
			{
				if(b[j]!=a[j-i+1])
				{
					f=1;
					break;
				}
			}
			if(!f)
			{
				op=1;
				break;
			}
		}
		if(!op) return ;
		int up=0;
		for(int i=1;i<=l;i++)
		{
			string c;
			for(int j=i;j<=l;j++)
			{
				c+=char(b[j]+'0');
				if(c>s) break;
				up+=(c!=s);
			}
				
		}
		if(up==k) 
		{
			flag=1;
			ans="";
			for(int i=1;i<=l;i++)  ans+=char(b[i]+'0');
		}
		return ;
	}
	b[x]=0;
	dfs(x+1,l);
	b[x]=1;
	dfs(x+1,l);
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k>>s;
		for(int i=1;i<=n;i++)
		{
			if(s[i-1]=='0') a[i]=0;
			else a[i]=1;
		}
		int up=0;
		for(int i=1;i<=n;i++)
		{
			string c="";
			for(int j=i;j<=n;j++)
				c+=s[j-1],up+=(c<s);
		}
		if(k<up) cout<<"Impossible\n";
		else if(k==up)
		{
			cout<<s<<"\n";
		}
		else
		{
			if(1){
				
			
			for(int i=n;i<=15;i++)
			{
				flag=0;
				dfs(1,i);
				if(flag)
				{
					cout<<ans<<"\n";
					break;
				}
			}	
			if(!flag)
			{
				cout<<"Impossible\n";
			}
			}
			else
			{
				
			}
		} 
		//cout<<n<<"a";
	}
	return 0; 
}
