#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=300,mod=998244353;
deque<int> a,b;int n,m;
bool check(vector<int> q){
	deque<int> c=a,d=b;
	for(auto v:q){
		if(v==0){
			int l=c.front();c.pop_front();
			int r=c.front();c.pop_front();
			c.push_back(l^r);		
		}
		else{
			int l=c.back();c.pop_back();
			int r=c.back();c.pop_back();
			c.push_front(l^r);				
		}
	}
	while(c.size()){
		if(c.back()!=d.back()) return 0;
		c.pop_back();
		d.pop_back();
	}
	return 1;
}
void solve1_2(){
	cin>>n>>m;
	a.clear();b.clear();
	for(int i=1;i<=n;i++){
		int k;cin>>k;
		a.push_back(k);
	}
	for(int i=1;i<=m;i++){
		int k;cin>>k;
		b.push_back(k);
	}
	int K=n-m;
	for(int i=0;i<(1<<K);i++){
		vector<int> q;
		for(int j=K-1;j>=0;j--) q.push_back(i>>j&1);
		if(check(q)){
			cout<<"Yes\n";
			for(auto v:q) cout<<v+1<<" ";cout<<"\n";
			return ;
		}
	}
	cout<<"No\n";
}
void solve3(){
	int n,m;cin>>n>>m;
	int ans=0;
	for(int i=1;i<=n;i++){
		int k;cin>>k;
		ans^=k;
	}
	if(ans==m){
		cout<<"Yes\n";
		for(int i=1;i<n;i++) cout<<1<<" ";cout<<"\n";
	}
	else cout<<"No\n";
}
void solve(int c){
	if(c==1||c==2) solve1_2();
	if(c==3) solve3();
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;cin>>c>>t;
	while(t--) solve(c);
	return 0;
}
