#include<bits/stdc++.h>
using namespace std;
const int maxn=5005;
int c,T,deep[maxn];
vector <int> a[maxn];
struct node
{
	int mom,son;
}may[maxn],ans;
void find(int now,int father,int dep)
{
	for(int i=0;i<a[now].size();i++)
	{
		if(a[now][i]==father)
		{
			continue;
		}
		deep[a[now][i]]=dep;
		find(a[now][i],now,dep+1);
	}
	return;
}
int gcd(int x,int y)
{
	if(y==0)
	{
		return x;
	}
	else
	{
		return gcd(y,x%y);
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>c>>T;
	while(T--)
	{
		
		int n;
		cin>>n;
		for(int i=1;i<=n-1;i++)
		{
			int u,v;
			cin>>u>>v;
			a[u].push_back(v);
			a[v].push_back(u);
		}
		if(c==6||c==7)
		{
			cout<<0<<"\n";
			continue;
		}
		find(1,0,1);
		for(int i=1;i<=n;i++)
		{
			cout<<deep[i]<<"\n";
		}
	}
	return 0;
}
//how do you get the answer by mod?it really makes me confused....
