#include<bits/stdc++.h>
using namespace std;

int a[260],b[260],usd[260],n,m,fl;
deque<int> q;

void dfs(int x){
	if(x>n-m){
		while(!q.empty()) q.pop_back();
		for(int i = 1;i <= n;i++) q.push_back(a[i]);
		for(int i = 1;i <= n-m;i++){
			if(!usd[i]){
				int x=q.front(),y;
				q.pop_front();
				y=q.front();
				q.pop_front();
				q.push_back(x^y);
			}else{
				int x=q.back(),y;
				q.pop_back();
				y=q.back();
				q.pop_back();
				q.push_front(x^y);
			}
		}bool f=0;
		for(int i = 1;i <= m;i++){
			if(q.front()!=b[i]) f=1;
			q.pop_front(); 
		}
		if(!f){
			cout<<"Yes\n";
			for(int i = 1;i <= n-m;i++) cout<<usd[i]+1<<' ';
			cout<<'\n';
			fl=1;
		}
		return;
	}
	usd[x]=0;
	dfs(x+1);
	if(fl)return;
	usd[x]=1;
	dfs(x+1);
	usd[x]=0;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout); 
	int c,t;
	cin>>c>>t;
	if(c==3){
		while(t--){
			int p=0;
			cin>>n>>m;
			for(int i = 1;i <= n;i++) cin>>a[i],p^=a[i];
			for(int i = 1;i <= m;i++) cin>>b[i];
			if(p!=b[1]){
				cout<<"No\n";
			}else{
				cout<<"Yes\n";
				for(int i = 1;i <= n-m;i++) cout<<1<<' ';
				cout<<'\n';
			}
		} 
		return 0;	
	}
	while(t--){
		cin>>n>>m;
		for(int i = 1;i <= n;i++) cin>>a[i];
		for(int i = 1;i <= m;i++) cin>>b[i];
		fl=0;
		dfs(1);
		if(!fl) cout<<"No\n";
	}
	return 0;
}

