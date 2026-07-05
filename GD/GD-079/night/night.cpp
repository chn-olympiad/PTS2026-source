#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll MAXN=250;
ll CASE,n,m,a[MAXN+5],b[MAXN+5];
stack<ll> st;
bool dfs(ll h,deque<ll> &x){
	if(h==m){
		deque<ll> an=x;
		for(ll i=1;i<=m;i++){
			if(an.front()!=b[i]) return false;
			an.pop_front();
		}
		cout<<"Yes\n";
		stack<ll> opt;
		while(!st.empty()){
			opt.push(st.top());
			st.pop();
		}
		while(!opt.empty()){
			cout<<opt.top()<<" ";
			opt.pop();
		}
		cout<<"\n";
		return true;
	}
	else{
		st.push(1);
		ll nx=x.front();x.pop_front();
		ll ny=x.front();x.pop_front();
		x.push_back(nx^ny);
		if(dfs(h-1,x)) return true;
		x.pop_back();
		x.push_front(ny);
		x.push_front(nx);
		st.pop();
		st.push(2);
		nx=x.back();x.pop_back();
		ny=x.back();x.pop_back();
		x.push_front(nx^ny);
		if(dfs(h-1,x)) return true;
		x.pop_front();
		x.push_back(ny);
		x.push_back(nx);
		st.pop();
	}
	return false;
}
void work(){
	cin>>n>>m;
	ll sm=0;
	for(ll i=1;i<=n;i++){
		cin>>a[i];
		sm^=a[i];
	}
	for(ll i=1;i<=m;i++){
		cin>>b[i];
		sm^=b[i];
	}
	if(sm!=0){
		cout<<"No\n";
		return ;
	}
	if(CASE==3){
		cout<<"Yes\n";
		for(ll i=m+1;i<=n;i++) cout<<"1 ";
		cout<<"\n";
	}
	else{
		deque<ll> dq;
		for(ll i=1;i<=n;i++) dq.push_back(a[i]); 
		if(!dfs(n,dq)) cout<<"No\n";
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ll t;
	cin>>CASE>>t;
	while(t--) work();
	return 0;
}
