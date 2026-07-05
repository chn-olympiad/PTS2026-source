#include<iostream>
#include<queue>
#include<vector>
using namespace std;
#define N 251
int cc,t,n,m,a[N],b[N],c[10*N];
void solvebf()
{
	for(int w=0;w<(1<<(n-m));w++)
	{
		int l=2*n;
		int r=l+n-1;
		for(int i=1;i<=n;i++)
		 c[l+i-1]=a[i];
		for(int i=1;i<=n-m;i++)
		if((w>>(i-1))&1)
		{
			c[--l]=(c[r]^c[r-1]);
			r-=2;
		}
		else
		{
			c[++r]=(c[l]^c[l+1]);
			l+=2;
		}
		bool chk=true;
		for(int i=l;i<=r;i++)
		if(c[i]!=b[i-l+1])
		 chk=false;
		if(chk)
		{
			cout<<"Yes"<<"\n";
			for(int i=1;i<=n-m;i++)
			if((w>>(i-1))&1)
			 cout<<2<<" \n"[i==n-m];
			else
			 cout<<1<<" \n"[i==n-m];
			if(n-m==0)
			 cout<<"\n";
			return;
		}
	}
	cout<<"No"<<"\n";
}
void solve1()
{
	int sum=0;
	for(int i=1;i<=n;i++)
	 sum^=a[i];
	if(sum!=b[1])
	{
		cout<<"No"<<"\n";
		return;
	}
	cout<<"Yes"<<"\n";
	for(int i=1;i<=n-m;i++)
	 cout<<1<<" \n"[i==n-m];
	if(n-m==0)
	 cout<<"\n";
}
void solve2()
{
	int sum=0;
	for(int i=1;i<=n;i++)
	 sum^=a[i];
	for(int l=1;l<=n;l++)
	{
		int ss=0;
		for(int r=l;r<=n;r++)
		{
			if(l==1&&r==n)
			 break;
			ss^=a[r];
			if(ss==b[1]&&(sum^ss)==b[2])
			{
				cout<<"Yes"<<"\n";
				for(int i=1;i<=n-m;i++)
				 cout<<1<<" \n"[i==n-m];
				if(n-m==0)
				 cout<<"\n";
				return;
			}
			if(ss==b[2]&&(sum^ss)==b[1])
			{
				cout<<"Yes"<<"\n";
				for(int i=1;i<=n-m;i++)
				 cout<<1<<" \n"[i==n-m];
				if(n-m==0)
				 cout<<"\n";
				return;
			}
		}
	}
	cout<<"No"<<"\n";
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>cc>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for(int i=1;i<=m;i++)
		{
			cin>>b[i];
		}
		if(n==m)
		{
			bool chk=true;
			for(int i=1;i<=n;i++)
			if(a[i]!=b[i])
			 chk=false;
			if(chk)
			 cout<<"Yes"<<"\n"<<"\n";
			else
			 cout<<"No"<<"\n";
			continue;
		}
		if(n<=16&&m<=16)
		{
			solvebf();
			continue;
		}
		if(m==1)
		{
			solve1();
			continue;
		}
		if(m==2)
		{
			solve2();
			continue;
		}
	}
}
