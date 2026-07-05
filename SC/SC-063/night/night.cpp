#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=305;
int C,T,n,m;
bool yes;
int a[N],b[N],v[N];
deque<int>c;
bool ok(){
	while(!c.empty())c.pop_front();
	for(int i=1;i<=n;i++)c.push_back(a[i]);
	for(int i=1;i<=n-m;i++){
		if(v[i]==1){
			int x=c.front();
			c.pop_front();
			int y=c.front();
			c.pop_front();
			c.push_back(x^y);
		}
		else{
			int x=c.back();
			c.pop_back();
			int y=c.back();
			c.pop_back();
			c.push_front(x^y);
		}
	}
	for(int i=1;i<=m;i++){
		int x=c.front();
		c.pop_front();
		if(x!=b[i])return false;
	}
	return true;
}
void dfs(int x){
	if(yes)return;
	if(x>n-m){
		if(ok()){
			yes=true;
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<v[i]<<' ';
			cout<<'\n';
		}
		return;
	}
	v[x]=1;
	dfs(x+1);
	v[x]=2;
	dfs(x+1);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;yes=false;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			int x=0;
			for(int i=1;i<=n;i++)x^=a[i];
			if(x==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<1<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		dfs(1);if(!yes)cout<<"No\n";
	}
	return 0;
}