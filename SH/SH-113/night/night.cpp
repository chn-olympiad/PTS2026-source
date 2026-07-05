#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int N=252;
int a[N],b[N];
int n,m;
int q[N*4],st,ed;
int ans[N];
bool dfs(int step)
{
	if(step>n-m)
	{
		bool flag=1;
		for(int i=st;i<ed;i++)
			if(q[i]!=b[i-st+1])
			{
				flag=0;
				break;
			}
		if(flag)
		{
			cout<<"Yes\n";
			for(int i=1;i<step;i++)
				cout<<ans[i]<<' ';
			cout<<endl;
			return 1;
		}
		return 0;
	}
	int x1=q[st],x2=q[st+1];
	st+=2;
	q[ed++]=x1^x2;
	ans[step]=1;
	if(dfs(step+1)) return 1;
	st-=2;ed--;
	q[st]=x1,q[st+1]=x2;
	
	x1=q[ed-1],x2=q[ed-2];
	q[--st]=x1^x2;ed-=2;
	ans[step]=2;
	if(dfs(step+1)) return 1;
	ed+=2;st++;
	q[ed-1]=x1;q[ed-2]=x2;
	return 0;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	int c,T;
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		if(c<=2)
		{
			st=n*1.5;ed=st;
			for(int i=1;i<=n;i++)
				q[ed++]=a[i];
			if(!dfs(1))
				cout<<"No\n";
		}
		else
		{
			int sum1=0,sum2=0;
			for(int i=1;i<=n;i++)
				sum1^=a[i];
			for(int i=1;i<=m;i++)
				sum2^=b[i];
			if(sum1==sum2)
			{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
					cout<<"1 ";
				cout<<'\n';
			}
			else
				cout<<"No\n";
		}
	}
	return 0;
}
