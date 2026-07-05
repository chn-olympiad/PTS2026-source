#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define fi first
#define se second
using namespace std;
const int N=250+10;
const int inf=0x3f3f3f3f3f3f3f3f;
int c,T,n,m;
int a[N],b[N];
void solve1()
{
	int k=n-m;
	if(!k)
	{
		bool fl=1;
		for(int i=1;i<=n;i++) if(a[i]!=b[i]) fl=0;
		if(fl) cout<<"Yes"<<endl<<endl;
		else cout<<"No"<<endl; 
		return ;
	}
	for(int i=0;i<(1<<k);i++)
	{
		deque<int> q;
		for(int j=1;j<=n;j++) q.push_back(a[j]);
		for(int j=0;j<k;j++)
		{
			if(!(i&(1<<j)))
			{
				int x=q.front();
				q.pop_front();
				int y=q.front();
				q.pop_front();
				q.push_back(x^y);
			}
			else
			{
				int x=q.back();
				q.pop_back();
				int y=q.back();
				q.pop_back();
				q.push_front(x^y);
			}
		}
		bool fl=1;
		for(int j=1;j<=m;j++)
		{
			if(b[j]!=q.front())
			{
				fl=0;
				break;
			}
			q.pop_front();
		}
		if(fl)
		{
			cout<<"Yes"<<endl;
			for(int j=0;j<k;j++) cout<<1+((i>>j)&1)<<" ";
			cout<<endl;
			return ;
		}
	}
	cout<<"No"<<endl;
}
void solve2()
{
	int num=0;
	for(int i=1;i<=n;i++) num^=a[i];
	if(num==b[1])
	{
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++) cout<<1<<" ";
		cout<<endl;
	}
	else cout<<"No"<<endl;
}
void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int j=1;j<=m;j++) cin>>b[j];
	if(c<=2)
	{
		solve1();
		return ;
	}
	if(c==3)
	{
		solve2();
		return ;
	}
	cout<<"No"<<endl; 
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
