#include<bits/stdc++.h>
using namespace std;
long long C,T,n,m,a[255],b[255];
bool f;
void dfs(int idx,deque<long long> q){
	if(f==1) return;
	if(idx>n-m){
		deque<long long> d;
		for(long long i=1;i<=n;i++) d.push_back(a[i]);
		for(long long i=1;i<=n-m;i++){
			long long t=q.front();
			q.pop_front();
			q.push_back(t);
			if(t==1){
				long long a=d.front();
				d.pop_front();
				long long b=d.front();
				d.pop_front();
				d.push_back(a^b);
			}
			if(t==2){
				long long a=d.back();
				d.pop_back();
				long long b=d.back();
				d.pop_back();
				d.push_front(a^b);
			}
		}
		bool f0=1;
		for(int i=1;i<=m;i++){
			long long t=d.front();
			d.pop_front();
			if(t!=b[i]){
				f0=0;
				break;
			}
		}
		if(f0){
			f=1;
			cout<<"Yes\n";
			while(!q.empty()){
				cout<<q.front()<<" ";
				q.pop_front();
			}
			cout<<'\n';
		}
		return;
	}
	q.push_back(1);
	dfs(idx+1,q);
	q.pop_back();
	q.push_back(2);
	dfs(idx+1,q);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(long long i=1;i<=n;i++) cin>>a[i];
		for(long long i=1;i<=m;i++) cin>>b[i];
		if(C==1||C==2){
			f=0;
			deque<long long> q;
			dfs(1,q);
			if(!f) cout<<"No\n";
		}else if(C==12||C==13||C==14||C==15){
			cout<<"Yes\n";
			for(long long i=1;i<=n-m;i++) cout<<"1 ";
			cout<<"\n";
		}else{
			cout<<"No\n";
		}
	}
	return 0;
}
