#include<bits/stdc++.h>
using namespace std;
int t,n,m,l,r;
int a[1000009],b[1000009],c[1000009],tmp[32][10009];
string s,ans;
void dfs(int x,int y)
{
	if(x>y)
	{
		int sum=0;
		for(int i=l;i<=r;i++)
		{
			if(c[i]==b[i-l+1])
			{
				sum++;
			}
			else
			{
				break;
			}
		}
		if(sum==m)
		{
			ans=s;
		}
		return ;
	}
	s=s+"1";
	for(int i=l;i<=r;i++)
	{
		tmp[x][i]=c[i];
	}
	r++;
	c[r]=c[l]^c[l+1];
	l+=2;
	dfs(x+1,y);
	l-=2;
	r--;
	for(int i=l;i<=r;i++)
	{
		c[i]=tmp[x][i];
	}
	s.pop_back();
	
	s=s+"2";
	for(int i=l;i<=r;i++)
	{
		tmp[x][i]=c[i];
	}
	l--;
	c[l]=c[r]^c[r-1];
	r-=2;
	dfs(x+1,y);
	r+=2;
	l++;
	for(int i=l;i<=r;i++)
	{
		c[i]=tmp[x][i];
	}
	s.pop_back();
	return ;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>t;
	cin>>t;
	while(t--)
	{
		ans="0";
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			c[i+n]=a[i];
		} 
		for(int i=1;i<=m;i++)
		{
		 	cin>>b[i];
		}
		l=n+1,r=n*2;
		dfs(1,n-m);
		if(ans[0]!='0')
		{
			cout<<"Yes"<<'\n';
			for(int i=0;i<ans.size();i++)
			{
				cout<<ans[i]<<' ';
			}
			cout<<'\n';
		}
		else
		{
			cout<<"No"<<'\n';
		}
	}
	return 0;
}
