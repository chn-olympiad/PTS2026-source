#include<bits/stdc++.h>
using namespace std;
int a[255],b[255],c[255];
	int n,m,fl;
void dfs(int p)
{
	if(p>n-m)
	{
		fl=1;
		deque<int> q;
		for(int i=1;i<=n;i++)
			q.push_back(a[i]); 
		for(int i=1;i<=n-m;i++)
		{
			if(c[i]&1)
			{
				int x=q.front();
				q.pop_front(); 
				int y=q.front();
				q.pop_front(); 
				q.push_back(x^y); 
			}
			else
			{
				int x=q.back();
				q.pop_back(); 
				int y=q.back();
				q.pop_back(); 
				q.push_front(x^y); 
			}
		}
		int cnt=0;
		while(!q.empty())
		{
			if(q.front()!=b[++cnt])
			{	
				fl=0;
				break;
			}
			q.pop_front(); 
		}
		return ;
	 } 
	c[p]=1;
	dfs(p+1);
	if(fl)
		return ;
	  c[p]=2;
	dfs(p+1);
	if(fl)
		return ;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int z,T;
	cin>>z>>T;
	while(T--)
	{
		int aa=0,bb=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i],aa^=a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i],bb^=b[i];
		if(n<=16)
		{
		 	dfs(1);
		 	if(fl)
		 	{
		 		cout<<"Yes\n";
		 		for(int i=1;i<=n-m;i++)
		 			cout<<c[i]<<" ";
		 		cout<<"\n";
		 		
			 }
		 	else
		 		cout<<"No\n";
		}
		else
		{
			if(aa!=bb)
			{
				cout<<"No\n";
			 } 
			else
			{
				cout<<"Yes\n";
		 		for(int i=1;i<=n-m;i++)
		 			cout<<1<<" ";
		 		cout<<"\n";	
			}
		}
	}
	return 0;
}
