#include<bits/stdc++.h>
#define N 255
using namespace std;
int c,t,n,m;
deque<int> a,b;
vector<int> path;
int num;
bool flag=0;
inline void dfs(){
//	cout<<"path:"; for(int i=0; i<path.size(); i++) cout<<path[i]<<" "; cout<<"\n";
//	cout<<"a:"; for(int i=0; i<a.size(); i++) cout<<a[i]<<" "; cout<<"\n"; 
//	cout<<"b:"; for(int i=0; i<b.size(); i++) cout<<b[i]<<" "; cout<<"\n"; 
//	cout<<"\n";
	if(flag) return;
	if(a.size()==b.size()){
		for(int i=0; i<a.size(); i++) if(a[i]!=b[i]) return;
		flag=1;
		return;
	}
	int memo1, memo2;
	memo1=a.front();
	a.pop_front();
	memo2=a.front();
	a.pop_front();
	a.push_back(memo1^memo2);
	path.push_back(1);
	dfs();
	if(flag) return;
	a.pop_back();
	a.push_front(memo2);
	a.push_front(memo1);
	path.pop_back();
	memo1=a.back();
	a.pop_back();
	memo2=a.back();
	a.pop_back();
	a.push_front(memo1^memo2);
	path.push_back(2);
	dfs();
	if(flag) return;
	a.pop_front();
	a.push_back(memo2);
	a.push_back(memo1);
	path.pop_back();
	return;
}
inline void solve(){
	flag=num=0;
	while(!a.empty()) a.pop_back();
	while(!b.empty()) b.pop_back();
	path.clear();
	cin>>n>>m;
	a.resize(n);
	b.resize(m);
	for(int i=0; i<n; i++) cin>>a[i], num^=a[i];
	for(int i=0; i<m; i++) cin>>b[i], num^=b[i];
	if(num!=0) {
		cout<<"No\n";
		return;
	}
	else{
		dfs();
		if(!flag){
			cout<<"No\n";
			return;
		}else{
			cout<<"Yes\n";
			for(int i=0; i<path.size(); i++) cout<<path[i]<<" ";
			cout<<"\n";
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}

/*
hack:
0 1
3 2
3 4 2
6 3
*/
