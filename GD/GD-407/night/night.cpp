#include <bits/stdc++.h>
#define endl '\n'
using namespace std;
const int N=250+10;

int c,T,n,m,a[N],b[N],t[N];
namespace bf
{
	list<int>q;
	void clean() {q.clear();}
	bool dfs(int st)
	{
//		cout<<st<<endl;
		if(st==n-m+1)
		{
			int c=1,flg=1;
			for(auto it=q.begin();it!=q.end();it++,c++) if((*it)!=b[c]) {flg=0;break;}
			if(flg)
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++) cout<<t[i]<<' ';
				cout<<endl;
				return 1;
			}
			return 0;
		}
		t[st]=2;
		int x=q.back();q.pop_back();int y=q.back();q.pop_back();
		q.push_front(x^y);
		bool t1=dfs(st+1);
		q.pop_front();q.push_back(y);q.push_back(x);
		if(t1) return 1;
		t[st]=1;
		x=q.front();q.pop_front();y=q.front();q.pop_front();
		q.push_back(x^y);
		bool t2=dfs(st+1);
		q.pop_back();q.push_front(y);q.push_front(x); 
		if(t2) return 1;
		return 0;
	}
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;
		int oo=0;
		for(int i=1;i<=n;i++) cin>>a[i],oo^=a[i];
		int o=0;
		for(int i=1;i<=m;i++) cin>>b[i],o^=b[i];
		if(o!=oo)
		{
			cout<<"No"<<endl;
			continue;
		}
		if(m==1)
		{
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++) cout<<1<<endl;
			continue;
		}
		if(n==m)
		{
			bool flg=1;
			for(int i=1;i<=n;i++) if(a[i]!=b[i]) flg=0;
			if(flg) cout<<"Yes"<<endl<<endl;
			else cout<<"No"<<endl;
			continue;
		}
		bf::clean();
		for(int i=1;i<=n;i++) bf::q.push_back(a[i]);
		bool t=bf::dfs(1);
		if(!t) cout<<"No"<<endl;
	}
	return 0;
}
