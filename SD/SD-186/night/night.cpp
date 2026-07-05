#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define pb push_back
#define fi first
#define se second
const int N=260;
const int P=1e9+7;

int n,m;
int a[N],b[N];

bool check()
{
	for(int i=1;i<=n;i++)if(a[i]!=b[i])return false;
	return true;
}

void solve1()
{
	cin>>n>>m;
	int k=n-m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(k==0)
	{
		cout<<(check()?"Yes\n\n":"No\n");
		return;
	}
	for(int s=0;s<(1<<k);s++)
	{
		deque<int> st;
		for(int i=1;i<=n;i++)st.pb(a[i]);
		for(int i=0;i<k;i++)
		{
			int x,y;
			if(s&(1<<i))
			{
				x=st.back();
				st.pop_back();
				y=st.back();
				st.pop_back();
				st.push_front(x^y); 
			}
			else
			{
				x=st.front();
				st.pop_front();
				y=st.front();
				st.pop_front();
				st.pb(x^y); 
			}
		}
		bool f=1;
		for(int i=1;i<=m;i++)
		{
			if(b[i]!=st.front()){
				f=0;
				break;
			}
			st.pop_front();
		}
		if(f)
		{
			cout<<"Yes\n";
			for(int i=0;i<k;i++)cout<<(1+bool(s&(1<<i)))<<' ';
			cout<<'\n';
			return;
		}
	} 
	cout<<"No\n";
}

void solve2()
{
	cin>>n>>m;
	int s1=0,s2=0;
	for(int i=1;i<=n;i++)cin>>a[i],s1^=a[i];
	for(int i=1;i<=m;i++)cin>>b[i],s2^=b[i];
	if(s1!=s2)
	{
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++)cout<<1<<' ';
	cout<<'\n';
	return;
}

void solve3()
{
	cin>>n>>m;
	int k=n-m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(k==0)
	{
		cout<<(check()?"Yes\n\n":"No\n");
		return;
	}
	int cnt=0;
	for(int i=1;i<=n;i++)cnt^=a[i];
	if(cnt!=b[1]){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n";
	for(int i=1;i<=k;i++)cout<<1<<' ';
	cout<<'\n';
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int taskid,T;
	cin>>taskid>>T;
	while(T--)
	{
		if(taskid<=2)solve1();
		else if(taskid==3)solve3();
		else solve2();
	}
	return 0;
}
