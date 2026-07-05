#include<iostream>
#include<cstdio>
#define int long long
using namespace std;
int n,m,a[300],b[300],v[300];
int hs(int q,int w)
{
	if(w-q+1==m)
	{
		for(int i=q;i<=w;i++)
			if(a[i]!=b[i-q+1])
				return 0;
		cout<<"Yes\n";
		for(int i=n;i>m;i--)
			cout<<v[i]<<' ';
		return 1;
	}
	int u=a[q],o=a[q+1],p;
	a[w+1]=u^o;
	v[w-q+1]=1;
	p=hs(q+2,w+1);
	a[q]=u;a[q+1]=o;
	if(p)
		return 1;
	u=a[w];o=a[w-1];
	a[q-1]=u^o;
	v[w-q+1]=2;
	p=hs(q-1,w-2);
	a[w]=u;a[w-1]=o;
	if(p)
		return 1;
	return 0;
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int sb,T;
	cin>>sb>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i+n];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		if(!hs(n+1,n+n))
			cout<<"No";
		cout<<'\n';
	}
	return 0;
}

