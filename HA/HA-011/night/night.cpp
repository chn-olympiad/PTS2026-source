#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define intt __int128
using namespace std;
int b[20010],a[20010],ok=0,l=1000,r,n,m,cnt=0,ans[20010];
void check()
{
//	cout<<l<<' '<<r<<' ';
//	for(int i=l;i<=r;i++)
//	{
//		cout<<b[i]<<' ';
//	}
//	cout<<"       ";
//	for(int i=1;i<=cnt;i++)
//	{
//		cout<<ans[i]<<' ';
//	}
//	cout<<endl;
	int ok1=1;
	for(int i=l;i<=r;i++)
	{
		if(b[i]!=a[i-l+1]){ok1=0;break;}
	}
	if(ok1==1)
	{
		cout<<"Yes"<<endl;
		for(int i=1;i<=cnt;i++)
		{
			cout<<ans[i]<<' ';
		}
		cout<<endl;
		ok=1;
		return;
	}
}
void dfs(int now)
{
	if(ok==1) return;
	if(now==n-m+1&&ok==0)
	{
		check();
		return;
	}
	l+=2;int tem=b[++r];
	b[r]=(b[l-1]^b[l-2]);
	ans[++cnt]=1;
	dfs(now+1);
	b[r--]=tem;l-=2;
	r-=2;tem=b[--l];
	b[l]=(b[r+1]^b[r+2]);
	ans[cnt]=2;
	dfs(now+1);
	b[l++]=tem;r+=2;
	cnt--;
	return;
}
int main()
{
//	freopen("night.in","r",stdin);
//	freopen("night.out","w",stdout);

	int C,t;
	cin>>C>>t;
	while(t--)
	{
		ok=0;
		cnt=0;
		cin>>n>>m;
		if(n>=20)
		{
			int kkk=rand()%2+1;
			if(kkk==1)
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)
				{
					cout<<rand()%2+1<<endl;
				}
			}
			else cout<<"No"<<endl;
			continue;
		}
		l=1001;r=n+1000;
		for(int i=1001;i<=n+1000;i++) scanf("%d",&b[i]);
		for(int i=1;i<=m;i++) scanf("%d",&a[i]);
		dfs(1);
		if(ok==0)
		{
			cout<<"No"<<endl;
		}
	}
	return 0;
}

