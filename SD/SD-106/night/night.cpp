#include<bits/stdc++.h>
using namespace std;
const int N=505;
int n,m,a[N],b[N];
deque<int> q;
bool check(){
	deque<int>tmp;
	int cnt=0;
	while(q.size()){
		cnt++;
		if(q.front()!=b[cnt])return false;
		tmp.push_back(q.front());
		q.pop_front();
	} 
	q=tmp;
	return true;
}
stack<int>stk;
bool dfs(int s){
	if(!s){
		if(check()){
			cout<<"Yes\n";
			return true;
		} return false;
	}
	int x=q.front();
	q.pop_front();
	int y=q.front();
	q.pop_front();
	q.push_back(x^y);
	if(dfs(s-1)) {
		stk.push(1); 
		return true;
	}
	q.pop_back();
	q.push_front(y);
	q.push_front(x);
	
	x=q.back();
	q.pop_back();
	y=q.back();
	q.pop_back();
	q.push_front(x^y);
	if(dfs(s-1)){
		stk.push(2);
		return true; 
	} 
	q.pop_front();
	q.push_back(y);
	q.push_back(x);
	
	return false;
} 
void print(){
	while(stk.size()){
		cout<<stk.top()<<' ';
		stk.pop();
	}
	cout<<'\n';
}
void solve(){
	while(!q.empty()) q.pop_back();
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i],q.push_back(a[i]);
	for(int i=1;i<=m;i++) cin>>b[i];
	if(dfs(n-m)) print();
	else cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
