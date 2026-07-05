#include<bits/stdc++.h>
using namespace std;
//priority_queue<int>q;
inline int read(){int x=0,f=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-')f=-1; c=getchar();}while(c>='0'&&c<='9'){x*=10;x+=(c-'0');c=getchar();}return x*f;}
int c,t,n,m;
int a[260],b[260];
int a1[260],a2[260],pt1,pt2;
inline void work()
{
	n=read(),m=read();
	for(int i=1;i<=n;i++)
		a[i]=read();
	for(int i=1;i<=m;i++)
		b[i]=read();
	if(c==1||c==2||c==0)
	{
		int ls=pow(2,n-m);
		for(int i=0;i<ls;i++)
		{
			int kk=i;
			for(int i=1;i<=n;i++)
				a1[i]=a[i];
			pt1=n;
			for(int l=0;l<n-m;l++)
			{
				if((kk>>l)&1)//1我从左边拿 
				{
					pt2=0;
					int ls=a1[1]^a1[2];
					for(int j=3;j<=pt1;j++)
						a2[++pt2]=a1[j];
					a2[++pt2]=ls;
				}
				else//0我从右边拿 
				{
					pt2=0;
					int ls=a1[pt1]^a1[pt1-1];
					a2[++pt2]=ls;
					for(int j=1;j<=pt1-2;j++)
						a2[++pt2]=a1[j];
				}
				swap(a1,a2),swap(pt1,pt2);
			}
			int fl=0;
			for(int l=1;l<=pt1;l++)
				if(a1[l]!=b[l])
					fl=1;
			if(fl==0)
			{
				cout<<"Yes"<<'\n';
				for(int l=0;l<n-m;l++)
				{
					if((kk>>l)&1)//1我从左边拿 
						cout<<1<<' ';
					else//0我从右边拿 
						cout<<2<<' ';
				}
				cout<<'\n';
				return ;
			}
		}
		cout<<"No"<<'\n';
		return ;
	}
	
	if(c==3||m==1)
	{
		int sum=0;
		for(int i=1;i<=n;i++)
			sum^=a[i];
		if(sum==b[1])
		{
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++)
				cout<<1<<' ';
			cout<<'\n';
		}
		else
			cout<<"No"<<'\n';
		return ;
	}

	if(c==4||c==5||c==6||m==2)
	{
		int fl=0;
		for(int i=2;i<n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				int ls1=0,ls2=0;
				for(int p=1;p<=i;p++)
					ls1^=a[p];
				for(int p=i+1;p<=j;p++)
					ls2^=a[p];
				for(int p=j+1;p<=n;p++)
					ls1^=a[p];
				if(b[1]==ls1&&b[2]==ls2)
				{
					cout<<"Yes"<<'\n';
					for(int p=1;p<=n-m;p++)
						cout<<1<<' ';
					cout<<'\n';
					return ;
				}
			}
		}
		cout<<"No"<<'\n';
		return ;
	}

	int sum1=0,sum2=0;
	for(int i=1;i<=n;i++)
		sum1^=a[i];
	for(int i=1;i<=m;i++)
		sum2^=b[i];
	if(sum1!=sum2)
		cout<<"No"<<'\n';
	else
	{
		cout<<"Yes"<<'\n';
		for(int i=1;i<=n-m;i++)
			cout<<1<<' ';
		cout<<'\n';
	}
	
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0),cout.tie(0);
	c=read(),t=read();
	while(t--)
	{
		work();
	}
	return 0;
}
