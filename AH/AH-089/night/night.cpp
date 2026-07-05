#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,T;
int n,m;
int a[505],b[505];
int use[505];
bool fd;
void dfs(int x){
	if(fd)return;
	if(x>n-m){
		deque<int> q;
		for(int i=1;i<=n;i++)q.push_back(a[i]);
		for(int i=1;i<=n-m;i++){
			int xx,yy;
			if(use[i]==1){
				xx=q.front();
				q.pop_front();
				yy=q.front();
				q.pop_front();
				q.push_back(xx^yy);
			}
			else{
				xx=q.back();
				q.pop_back();
				yy=q.back();
				q.pop_back();
				q.push_front(xx^yy);
			}
		}
		for(int i=1;i<=m;i++){
			int g=q.front();
			if(g!=b[i])return;
			q.pop_front();
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<use[i]<<" ";
		cout<<"\n";
		fd=1;
		return;
	}
	use[x]=1;
	dfs(x+1);
	use[x]=2;
	dfs(x+1);
}
void solve(){
	fd=0;
	memset(use,0,sizeof use);
	dfs(1);
	if(!fd)cout<<"No\n";
}
void solve2(){
	int s=a[1];
	for(int i=2;i<=n;i++){
		s=s^a[i];
	}
	if(s==b[1]){
		cout<<"Yes\n";
		for(int i=0;i<n-m;i++)cout<<"1 ";
		cout<<"\n";
	}
	else cout<<"No\n";
}
void solve3(){
	int s=a[1],s2=b[1];
	for(int i=2;i<=n;i++)s2=s2^a[i];
	for(int i=2;i<=n;i++)s=s^a[i];
	if(s==s2){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<"1 ";
		cout<<"\n";
	}
	else cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(NULL);cin.tie(NULL);cout.tie(NULL);
	cin>>C>>T;
	while(T--){
		fd=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(C>=1&&C<=2){
			solve();
			continue;
		}
		if(C==3||m==1){
			solve2();
			continue;
		}
		solve3();
	}
	return 0;
}
/*













*/
