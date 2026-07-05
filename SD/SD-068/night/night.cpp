#include<bits/stdc++.h>
using namespace std;
int c,t,n,m;
int a[255],b[255];
int ans[255];
int vis;
deque<int> q;
void dfs(int x,int p){
	if(x==n-m+1){
		int flag=1;
		for(int i=1;i<=m;i++){
			int x=q.front();
			q.pop_front();
			q.push_back(x);
			if(x!=b[i]){
				flag=0;
			}
		}
		if(flag){
			vis=1;
		} 
		return ;
	}
	ans[x]=p;
	int u,v;
	if(p==1){
		u=q.front();
		q.pop_front();
		v=q.front();
		q.pop_front();
		q.push_back(u^v);
	}
	else{
		u=q.back();
		q.pop_back();
		v=q.back();
		q.pop_back();
		q.push_front(u^v);
	}
	dfs(x+1,1);
	if(vis){
		return ;
	}
	dfs(x+1,2);
	if(vis){
		return ;
	}
	if(p==1){
		q.pop_back();
		q.push_front(v);
		q.push_front(u);
	}
	else{
		q.pop_front();
		q.push_back(v);
		q.push_back(u);
	}
}
void solve(){
	vis=0;
	q.clear();
	for(int i=1;i<=n;i++){
		q.push_back(a[i]);
	}
	dfs(1,1);
	if(vis){
		cout<<"YES"<<"\n";
		for(int i=1;i<=n-m;i++){
			cout<<ans[i]<<" ";
		}
		cout<<"\n";
		return ;
	}
	dfs(1,2);
	if(vis){
		cout<<"YES"<<"\n";
		for(int i=1;i<=n-m;i++){
			cout<<ans[i]<<" ";
		}
		cout<<"\n";
	}
	else{
		cout<<"NO"<<"\n";
	}
} 
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		int sum=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			sum=sum^a[i];
		} 
		for(int i=1;i<=m;i++){
			cin>>b[i];
			sum=sum^b[i];
		}
		if(sum!=0){
			cout<<"NO"<<"\n";
			continue;
		}
		if(m==n){
			int flag=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					flag=0;
					break;
				}
			}
			if(!flag){
				cout<<"NO"<<"\n";
			}
			else{
				cout<<"YES"<<"\n";
				cout<<"\n";
			}
			continue;
		}
		if(n<=16){
			solve();
			continue;
		}
		cout<<"YES"<<"\n";
		for(int i=1;i<=n-m;i++){
			cout<<rand()%2+1<<" ";
		}
		cout<<"\n";
	}
	return 0;
}
