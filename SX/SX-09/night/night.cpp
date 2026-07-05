#include<bits/stdc++.h>
#define N 300
using namespace std;
int a[N],b[N];
int n,m;
namespace _1_{
	int c[20];
	deque<int> q;
	vector<int> ans;
	bool fd;
	void dfs(int k){
		if(fd) return;
		if(k==m){
			bool ok=1;
			for(int i=1;i<=m;++i){
				c[i]=q.front();q.pop_front();
				if(c[i]!=b[i]) ok=0;
			}
			for(int i=1;i<=m;++i) q.push_back(c[i]);
			if(ok){
				fd=1;
				cout<<"Yes\n";
				for(auto i:ans) cout<<i<<" ";cout<<'\n';
			}
			return;
		}
		int x=q.front();q.pop_front();
		int y=q.front();q.pop_front();
		q.push_back(x^y);
		ans.push_back(1);
		dfs(k-1);
		q.pop_back();
		q.push_front(y),q.push_front(x);
		ans.pop_back();

		x=q.back();q.pop_back();
		y=q.back();q.pop_back();
		q.push_front(x^y);
		ans.push_back(2);
		dfs(k-1);
		q.pop_front();
		q.push_back(y),q.push_back(x);
		ans.pop_back();
	}
	void solve(){
		cin>>n>>m;
		while(!q.empty()) q.pop_front();
		for(int i=1;i<=n;++i) cin>>a[i],q.push_back(a[i]);
		for(int i=1;i<=m;++i) cin>>b[i];
		fd=0;
		dfs(n);
		if(!fd) cout<<"No\n";
	}
}
namespace _2_{
	void solve(){
		cin>>n>>m;
		int c=0;
		for(int i=1;i<=n;++i) cin>>a[i],c^=a[i];
		for(int i=1;i<=m;++i) cin>>b[i];
		if(m==1){
			if(c==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-1;++i) cout<<1<<" ";cout<<'\n';
			}else{
				cout<<"No\n";
			}
		}else{
			cout<<"wobuhui\n";
		}
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,T;
	cin>>c>>T;
	if(c<=2){
		using namespace _1_;
		while(T--) solve();
	}else{
		using namespace _2_;
		while(T--) solve();
	}
	return 0;
}