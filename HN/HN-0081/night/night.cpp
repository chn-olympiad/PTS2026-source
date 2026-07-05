#include<bits/stdc++.h>
using namespace std;
int n,m;
int pd=0;
int f[25];
int a[205],b[205];
void dfs(int x){
	if(pd)return;
	if(x==n-m+1){
		deque<int>p;
		for(int i=1;i<=n;i++)p.push_back(a[i]);
		for(int i=1;i<=n-m;i++){
			if(f[i]==1){
				int x=p.front();
				p.pop_front();
				int y=p.front();
				p.pop_front();
				p.push_back(x^y);
			}
			else{
				int x=p.back();
				p.pop_back();
				int y=p.back();
				p.pop_back();
				p.push_front(x^y);
			}
		}
		for(int i=1;i<=m;i++){
			if(b[i]!=p.front())return;
			p.pop_front();
		}
		pd=1;
		cout<<"YES\n";
		for(int i=1;i<=n-m;i++)cout<<f[i]<<" ";
		cout<<"\n";
		return;
	}
	f[x]=1;
	dfs(x+1);
	f[x]=2;
	dfs(x+1);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	// cout<<1000ll*(1<<14)*14;
	int ID,T;
	cin>>ID>>T;
	while(T--){
		cin>>n>>m;
		pd=0;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			int yh=0;
			for(int i=1;i<=n;i++)yh^=i;
			if(yh==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
					cout<<"\n";
			}
			else cout<<"No\n";
			continue;
		}
		if(ID<=2){
			dfs(1);
			if(!pd)cout<<"No\n";
		}
	}
	return 0;
}