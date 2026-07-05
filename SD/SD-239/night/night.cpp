#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,T;
int a[1005];
int b[1005];

int n,m;

int vis[1005];

deque<int>q;

inline int dfs(int x){
	if (x==n-m+1){
		while(q.size()){
			q.pop_front(); 
		}
		for (int i=1;i<=n;i++){
			q.push_back(a[i]);
		} 
		for (int i=1;i<=n-m;i++){
			if (vis[i]==1){
				int x=q.front();
				q.pop_front();
				x^=q.front();
				q.pop_front();
				q.push_back(x);
			}
			else{
				int x=q.back();
				q.pop_back();
				x^=q.back();
				q.pop_back();
				q.push_front(x);
			}
		}
		for (int i=1;i<=m;i++){
			int x=q.front();
			q.pop_front();
			if (x!=b[i]){
				return 0;
			}
		}
		cout<<"Yes\n";
		for (int i=1;i<=n-m;i++){
			cout<<vis[i]<<' ';
		}
		cout<<"\n";
		return 1;
	}
	vis[x]=1;
	if (dfs(x+1)){
		return 1;
	}
	vis[x]=2;
	if (dfs(x+1)){
		return 1;
	}
	return 0;
}


int sum[1005];


inline void solve(){
	int c1=0;
	int c2=0;
	sum[0]=0;
	cin>>n>>m;
	for (int i=1;i<=n;i++){
		cin>>a[i];
		c1^=a[i];
		sum[i]=sum[i-1]^a[i];
	}
	for (int i=1;i<=m;i++){
		cin>>b[i];
		c2^=b[i];
	}
	if (c1!=c2){
		cout<<"No\n";
		return;
	}
	if (n==m){
		for (int i=1;i<=n;i++){
			if (a[i]!=b[i]){
				cout<<"No\n";
				return;
			}
		}
		cout<<"Yes\n\n";
		return;
	}
	if (n<=16){
		if (!dfs(1)){
			cout<<"No\n";
		}
		return;
	}
	if (m==1){
		int ans=0;
		for (int i=1;i<=n;i++){
			ans^=a[i];
		}
		if (ans!=b[1]){
			cout<<"No\n";
		}
		else{
			cout<<"Yes\n"; 
			for (int i=1;i<=n-m;i++){
				cout<<1<<' ';
			}
			cout<<"\n";
		}
		return;
	}
	cout<<"No\n";
	return;
	
	
	
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	while (T--){
		solve();
	}
	
	
	return 0;
}
