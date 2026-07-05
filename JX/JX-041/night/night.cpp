#include<bits/stdc++.h>
#define int long long
#define double long double
#define endl '\n'
#define pb push_back
#define gc getchar
using namespace std;
const int inf=LLONG_MAX>>1;
int C,T,n,m,b[10005],l,r;
vector<int> ans;
bool f;
deque<int> a;
inline void dfs(const int now)
{
	if(f)return;
	if(now>n-m)
	{
		bool ff=1;
		for(int i=1;i<=m;i++)
		{
			int xx=a.back();a.pop_back();
			if(xx!=b[i])ff=0;
			a.push_front(xx);
		}
		if(ff)f=1;
		return;
	}
	deque<int> b=a;
	vector<int> xx=ans;
	ans.pb(1);
	int x=a.back();a.pop_back();
	int y=a.back();a.pop_back();
	a.push_front(x^y);
	dfs(now+1);
	if(f)return;
	ans=xx;
	a=b;
	
	ans.pb(2);
	x=a.front();a.pop_front();
	y=a.front();a.pop_front();
	a.pb(x^y);
	dfs(now+1);
	if(f)return;
	ans=xx;
	a=b;
}
signed main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--)
	{
		cin>>n>>m;
		ans.clear(),f=0;
		vector<int> c(n+1);
		while(!a.empty())a.pop_front();
		for(int i=1,x;i<=n;i++)
			cin>>x,c[i]=x,a.push_front(x);
		for(int i=1;i<=m;i++)
			cin>>b[i];
		if(C<=2)
		{
			dfs(1);
			if(f)
			{
				cout<<"Yes\n";
				for(auto xx:ans)cout<<xx<<" ";
				cout<<endl;
			}
			else cout<<"No\n";
			continue;
		}
		if(C==3)
		{
			for(int i=1;i<n;i++)
				a.front()^=a.back(),a.pop_back();
			if(a.front()==b[1])
			{
				cout<<"Yes\n";
				for(int i=1;i<n;i++)cout<<"1 ";
				cout<<endl;
			}
			else cout<<"No\n";
			continue;
		}
		if(n==m)
		{
			bool f=1;
			for(int i=1;i<=m&&f;i++)
			{
				if(a.back()!=b[i])f=0;
				a.pop_back();
			}
			if(f)cout<<"Yes\n\n";
			else cout<<"No\n";
			continue;
		}
		if(n%3==0)
		{
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<"1 ";
		cout<<endl;
	}
	return 0;
}
//gygygygygygygygy
//200pts please!
//rp+=inf!
