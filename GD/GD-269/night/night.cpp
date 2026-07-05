#include<bits/stdc++.h>
using namespace std;

const int N=255; 
int id,t,n,m,tp,a[N],b[N];
deque<int>q;
inline bool check(int s){
	while(!q.empty()) q.pop_back();
	for(int i=1;i<=n;++i) q.push_back(a[i]);
	for(int j=0,x;j<tp;++j){
		if((s>>j)&1){
			x=q.front();
			q.pop_front();
			q.push_back(x^q.front());
			q.pop_front();
		}
		else{
			x=q.back();
			q.pop_back();
			q.push_front(x^q.back());
			q.pop_back();
		}
	}
	for(int j=1;j<=m;++j){
		if(q.front()!=b[j]) return false;
		q.pop_front();
	}
	return true;
}
inline void work2(){
	
}
inline void solve(){
	cin>>n>>m,tp=n-m;
	for(int i=1;i<=n;++i) cin>>a[i];
	for(int i=1;i<=m;++i) cin>>b[i];
	if(5<=id&&id<=6){
		work2();
		return;
	}
	if(m==1){
		int res=0;
		for(int i=1;i<=n;++i) res^=a[i];
		if(res==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;++i) cout<<1<<' ';
			cout<<'\n';
		}
		else cout<<"No\n";
		return;
	}
	int mx=1<<tp;
	for(int j=0;j<mx;++j){
		if(check(j)){
			cout<<"Yes\n";
			for(int k=0;k<tp;++k) cout<<2-((j>>k)&1)<<' ';
			cout<<"\n"; 
			return;
		}
	}
	cout<<"No\n";
} 
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>id>>t;
	while(t--) solve();
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
