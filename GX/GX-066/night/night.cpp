#include<bits/stdc++.h>
using namespace std;
#define int long long 
deque<int>a1;
deque<int>a2;
int n,m;
int c,t;
int a[100000],b[1000000];
int st[100];
int pst[100];
int flag=0;
int sp;
void go(int x)
{
	//cout<<x<<endl;
	if(x==sp+1)
	{
		//cout<<1<<endl;
		for(int i=1;i<=n;i++)
		{
			a2.push_back(a[i]);
		}
		for(int i=1;i<=sp;i++)
		{
			if(st[i]==1)
			{
				int p1,p2;
				p1=a2.front();
				a2.pop_front();
				p2=a2.front();
				a2.pop_front();
				p2^=p1;
				a2.push_back(p2);
			}
			else
			{
				int p11,p12;
				p11=a2.back();
				a2.pop_back();
				p12=a2.back();
				a2.pop_back();
				p12=p11^p12;
				a2.push_front(p12);
			}
		}
		int f2=1;
		for(int i=1;i<=m;i++)
		{
			int aq=a2.front();
			a2.pop_front();
			if(aq!=b[i])
			{
				f2=0;
			}
		}
		if(f2==1)
		{
			flag=1;
			for(int i=1;i<=sp;i++)
			{
				pst[i]=st[i];
			}
		}
		return;
		
	}		
	for(int i=1;i<=2;i++)
	{
		st[x]=i;
		go(x+1);
	}
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		if(n==m)
		{
			flag=1;
			for(int i=1;i<=n;i++)
			{
				cin>>a[i];
			}
			for(int i=1;i<=m;i++)
			{
				cin>>b[i];
				if(a[i]!=b[i])
				{
					flag=0;
				}
			}
			if(flag==1)
			{
				cout<<"Yes"<<endl;
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
		}
		else if(n<=16)
		{
			flag=0;
			for(int i=1;i<=n;i++)
			{
				cin>>a[i];
				a1.push_back(a[i]);
			}
			for(int i=1;i<=m;i++)
			{
				cin>>b[i];
			}
			sp=n-m;
			go(1);
			if(flag==1)
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<=sp;i++)
				{
					cout<<pst[i]<<" ";
				}
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
		}
		else
		{
			int aw=a[m];
			for(int i=m+1;i<=n;i++)
			{
				aw=aw^a[i];
			}
			if(aw==b[m])
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<=(n-m);i++)
				{
					cout<<2<<" ";
				}
				cout<<endl;
			}
			else
			{
				cout<<"No"<<endl;
			}
		
		}
		
	}
	return 0;
}
		
	
