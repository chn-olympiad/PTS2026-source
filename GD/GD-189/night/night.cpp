#include<bits/stdc++.h>
using namespace std;
int c,T,n,m,a[300],b[300],ans[300];

int s[300],l,r,f; 
void dfs(int x)
{
	if(x > n-m)
	{
		int flag = 1;
		for(int i=1;i<=m;i++)
		{
			if(s[l+i-1] != b[i])
			{
				flag = 0 ;
				break;
			}
		}
		
		f = flag;
			
		return;
	}
	int p1,p2;
	
	ans[x] = 1;
	p1 = s[l++];
	p2 = s[l++];
	s[++r] = p1^p2;
	
	dfs(x+1);
	if(f)
		return;
		
	s[--l] = p2;
	s[--l] = p1;
	r--;
	
	
	ans[x] = 2;
	p1 = s[r--];
	p2 = s[r--];
	s[--l] = p1^p2;
	
	dfs(x+1);
	if(f)
		return;
	
	s[++r] = p2;
	s[++r] = p1;
	l++;
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			s[i+100] = a[i];
		}
		for(int i=1;i<=m;i++)
			cin>>b[i];
		l = 100+1 , r = 100+n ,f = 0;
		dfs(1);
		
		if(f)
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m-1;i++)
				cout<<ans[i]<<" ";
			if(n-m > 0)
				cout<<ans[n-m];
			cout<<"\n";
		}
		else
			cout<<"No\n";
	}
	
	return 0;
} 
