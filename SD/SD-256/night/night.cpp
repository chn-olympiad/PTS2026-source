#include<bits/stdc++.h>

#define int long long

using namespace std;

const int N=21;
int n,m,a[N],b[N];
vector<int> v;
vector<int> opt;
bool f;

void dfs(int step)
{
	if(f) return;
	if(step==n-m+1)
	{
		for(int i=1;i<=m;i++) 
			if(v[i-1]!=b[i])
			{
				return;
			}
		f=1;
		cout<<"Yes\n";
		for(int i:opt) cout<<i<<" "; 
	} 
	vector<int> tmp=v,copy=v;
	int x=v[0]^v[1];
	for(int i=2;i<v.size();i++) tmp[i-1]=v[i];
	tmp[v.size()-2]=x;
	v=tmp;
	opt.push_back(1);
	dfs(step+1);
	v=copy; 
	int x=v[v.size()-1]^v[v.size()-2];
	for(int i=0;i<v.size()-1;i++) tmp[i+1]=v[i];
	tmp[0]=x;
	v=tmp;
	opt.push_back(2);
	dfs(step+1);
	v=copy;
}

void solve()
{
	cin>>n>>m;
	v.clear();
	opt.clear();
	int xors=0;
	f=0;
	for(int i=1;i<=n;i++) cin>>a[i],xors^=a[i],v.push_back(a[i]);
	for(int i=1;i<=m;i++) cin>>b[i];
	if(c<=2)
	{
		dfs(1);
		if(!f) cout<<"No\n";
	}
	else if(c==3)
	{
		if(xors!=b[1]) cout<<"No\n";
		else 
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-1;i++) cout<<1<<" ";
		}
	}
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout); 
	cin>>c>>t;
	while(t--) solve();
}
