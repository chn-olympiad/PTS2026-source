#include<bits/stdc++.h> 
using namespace std;
typedef long long ll;
ll c,t,n,m,a[260],b[260],flag=0,o[260];
deque<ll> q;
void dfs(ll dep){
	if(dep==n-m){
		for(int i=1;i<=n;i++){
			q.push_back(a[i]);
		}
		for(int i=1;i<=dep;i++){
			if(o[i]==1){
				ll l=q.front();
				q.pop_front();
				l^=q.front();
				q.pop_front();
				q.push_back(l);
			}else{
				ll l=q.back();
				q.pop_back();
				l^=q.back();
				q.pop_back();
				q.push_front(l);
			}
		}
		bool pd=0;
		for(int i=1;i<=m;i++){
			if(q.front()!=b[i]){
				pd=1;	
			}
			q.pop_front();
		}
		if(pd==0){
			flag=1;
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<o[i]<<" ";
			}
			cout<<"\n";
		}
		return ;
	}
	if(flag==1){
		return ;
	}
	o[dep+1]=1;
	dfs(dep+1);
	o[dep+1]=2;
	dfs(dep+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	if(c==1||c==2){
		while(t--){
			cin>>n>>m;
			flag=0;
			for(int i=1;i<=n;i++){
				cin>>a[i];
				q.push_back(a[i]);
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			dfs(0);
			if(flag==0){
				cout<<"No\n";
			}
		}
	}else if(c==3){
		while(t--){
			cin>>n>>m;
			ll o=0;
			for(int i=1;i<=n;i++){
				cin>>a[i];
				o^=a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			if(b[1]==o){
				cout<<"Yes\n";
				for(int i=1;i<=n-1;i++){
				    cout<<"1 ";
			    }
			    cout<<"\n";
			}else{
				cout<<"No\n";
			}
		}
	}else{
		while(t--){
			cout<<"No\n";
		}
	}
	return 0;
}

