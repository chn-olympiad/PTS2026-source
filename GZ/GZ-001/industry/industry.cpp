#include<bits/stdc++.h>
using namespace std;
int c,n,m,s,t,ox,oy,r,ans;
vector<int>v[100010],a[100010];
void tf(int x,int y){for(int i=0;i<a[y].size();i++)  a[x].push_back(a[y][i]+1);}
void dfs(int fa,int x)
{
	for(int i=0;i<v[x].size();i++)
	{
		int y=v[x][i];
		if(y!=fa)  dfs(x,y),tf(x,y),tf(fa,y);
	}
	if(a[x].size()==0)  a[x].push_back(1);
}
int js(int x,int y)
{
	for(int i=0;i<min(a[x].size(),a[y].size());i++)
	{
		if(a[x][i]>a[y][i])  return 1;
		else  if(a[x][i]<a[y][i])  return 0;
	}
	if(a[x].size()>a[y].size())  return 1;
	else  return 0;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int x,y;
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	cin>>m;
	while(m--)
	{
		ans=0;
		cin>>s>>t>>ox>>oy>>r;
		dfs(0,s);
		for(int i=1;i<=n;i++)
		{
			sort(a[i].begin(),a[i].end());
			for(int j=0;j<=a[i].size()/2;j++)  swap(a[i][j],a[i][a[i].size()-j]);
		}
		ans++;
		for(int i=1;i<=n;i++)  if(i!=t)  ans+=(js(i,t));
		cout<<(ans<=r)<<endl;
		for(int i=1;i<=n;i++)  a[i].clear();
	}
	return 0;
}
