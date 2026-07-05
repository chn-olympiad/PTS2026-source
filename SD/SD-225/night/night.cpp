#include<bits/stdc++.h>
using namespace std;
int TEXT,T,n,m,f;
int a[305],b[305],vis[305];
void dfs(int xian){
	if(xian+m==n+1){
		deque <int>	q;
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		for(int i=1;i<xian;i++){
			if(vis[i]==1){
				int p=q.front();q.pop_front();
				int pp=q.front();q.pop_front();
				q.push_back(p^pp);
			}
			if(vis[i]==2){
				int p=q.back();q.pop_back();
				int pp=q.back();q.pop_back();
				q.push_front(p^pp);
			}
		}
		for(int i=1;i<=m;i++){
			if(b[i]!=q.front()) return;
			q.pop_front();
		}
		f=1;
		cout<<"Yes"<<'\n';
		for(int i=1;i<xian;i++) cout<<vis[i]<<' ';
		return;
	}
	vis[xian]=1;
	dfs(xian+1);
	if(f==1) return;
	vis[xian]=2;
	dfs(xian+1);
	vis[xian]=0;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>TEXT>>T;
	while(T--){
		cin>>n>>m;f=0;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n==m){
			f=1;
			for(int i=1;i<=n;i++)
				if(a[i]!=b[i]) f=0;
			if(f==1) cout<<"Yes"<<'\n'<<'\n';
			else cout<<"No"<<'\n';
		}
		if(TEXT<=2){
			dfs(1);
			if(f==0) cout<<"No";
			cout<<'\n';
			continue;
		}
		if(TEXT==3){
			for(int i=1;i<=n;i++) b[2]^=a[i];
			if(b[1]!=b[2]) cout<<"No"<<'\n';
			else{
				cout<<"Yes"<<'\n';
				for(int i=1;i<n;i++) cout<<1<<' ';
				cout<<'\n';
			}
			continue;
		}
		if(TEXT<=6){
			int zong=0,ke=b[1]^b[2];
			for(int i=1;i<=n;i++) zong^=a[i];
			if(ke!=zong){
				cout<<"No"<<'\n';
				continue;
			}
			for(int l=1;l<=n;l++){
				int xian=0;
				for(int r=l;r<=n;r++){
					xian^=a[r];
					if(l<=2&&r>=n-1&&(l!=1||r!=n)) continue;
					if(xian==b[2]||xian==b[1]){
						cout<<"Yes"<<'\n';f=1;
						for(int i=1;i<=n-m;i++) cout<<1<<' ';
						cout<<'\n';
						break;
					}
				}
				if(f==1) break;
			}
			if(f==0) cout<<"No"<<'\n';
			continue;
		}
	}
}
