#include<bits/stdc++.h>
using namespace std;
const int N = 260;
int a[N],b[N];
int n,m;
void sub1()
{
	for(int i=0;i<(1<<(n-m));i++)
	{
		deque<int> dq;
		for(int j=1;j<=n;j++) dq.push_back(a[j]);
		for(int j=1;j<=n-m;j++)
		{
			if(i&(1<<(j-1)))
			{
				int res1=dq.front();
				dq.pop_front();
				int res2=dq.front();
				dq.pop_front();
				dq.push_back(res1^res2);
			}	
			else
			{
				int res1=dq.back();
				dq.pop_back();
				int res2=dq.back();
				dq.pop_back();
				dq.push_front(res1^res2);				
			}
		}	
		bool flag=1;
		for(int j=1;j<=m;j++) 
		{
			if(dq.front()!=b[j]) 
			{
				flag=0;
				break;
			}
			dq.pop_front();
		}
		if(flag)
		{
			cout<<"Yes\n";
			for(int j=1;j<=n-m;j++)
			{
				if(i&(1<<(j-1)))
				{
					cout<<1<<' ';
				}	
				else
				{
					cout<<2<<' ';				
				}
			}	
			cout<<'\n';
			return;		
		}
	}	
	cout<<"No\n";
}
void sub2()
{
	int tmp=0;
	for(int i=1;i<=n;i++) tmp^=a[i];
	if(tmp==b[1])
	{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<2<<' ';
		cout<<'\n';
	}
	else
	{
		cout<<"No\n";
	}
}
int c,_;
void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(c==2||c==1)sub1();
	if(c==3) sub2();
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>_;
	while(_--) solve();
	return 0;
}
