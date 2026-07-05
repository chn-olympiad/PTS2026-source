#include<bits/stdc++.h>
using namespace std;
int c,t,n,m;
int ab[300],b[300]; 
bool flag=0;
int ans[300];
void dfs(int a[],int op[20],int nn)
{
	cout<<nn<<":\n";
	for(int i=1;i<=nn;i++) cout<<a[i]<<" ";
	cout<<"\n";
	if(nn==m)
	{
		for(int i=1;i<=nn;i++)
			if(a[i]!=b[i]) return ;
		flag=1;
		for(int i=1;i<=n-m;i++) ans[i]=op[i];
		return ;
	}
	int aa[20];
	for(int i=1;i<=nn;i++) aa[i]=a[i];
	for(int i=1;i<=nn-2;i++) a[i]=a[i+2];
		for(int i=1;i<=nn-2;i++) cout<<a[i]<<" ";
	cout<<"a\n"; cout<<nn<<"A";
	a[nn-1]=aa[1]^aa[2];
	op[n-nn+1]=1;
		for(int i=1;i<=nn-2;i++) cout<<a[i]<<" ";
	cout<<"a\n";
	dfs(a,op,nn-1);
	op[n-nn+1]=2;
	for(int i=1;i<=nn-2;i++) a[i+1]=aa[i];
	a[1]=aa[nn]^aa[nn-1];
	dfs(a,op,nn-1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		long long s=0,ss=0;
		for(int i=1;i<=n;i++) 
		{
			cin>>ab[i];
			s^=ab[i];
		}
		for(int i=1;i<=m;i++) 
		{
			cin>>b[i];
			ss^=b[i];
		}
		if(s!=ss)
		{
			cout<<"No\n";
		}
		else
		{
		//	flag=0;
		//	dfs(ab,ab,n);
		//	if(!flag) cout<<"No\n";
		//	else
			
		//	{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<1<<" ";
				cout<<"\n";
		//	}
		}
	}
	return 0;
}
