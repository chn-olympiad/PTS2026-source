#include <bits/stdc++.h>
#define MAXN 252
using ll = long long;
using namespace std;
int n,m;
int a[MAXN],b[MAXN];
bool check(int S){
	deque<int> q;
	for(int i=1;i<=n;i++)q.push_back(a[i]);
	for(int i=0;i<n-m;i++){
		int bit = (S>>i)&1;
		if(bit == 0){
			int x = q.front(); q.pop_front();
			int y = q.front(); q.pop_front();
			q.push_back(x^y);
		}else{
			int x = q.back(); q.pop_back();
			int y = q.back(); q.pop_back();
			q.push_front(x^y);
		}
	}
	for(int i=1;i<=m;i++){
		if(q.front()!=b[i])return false;
		q.pop_front();
	}
	return true;
}
void solve(){
	cin>>n>>m;
	int x=0,y=0;
	for(int i=1;i<=n;i++)cin>>a[i], x^=a[i];
	for(int i=1;i<=m;i++)cin>>b[i], y^=b[i];
	if(x!=y){
		cout<<"No\n";
		return;
	}
	if(m==1){
		cout<<"Yes\n";
		return;
	}
	int t = n-m;
	for(int S=0;S<(1<<t);S++){
		if(check(S)){
			cout<<"Yes\n";
			for(int i=0;i<t;i++){
				int bit = (S>>i)&1;
				cout<<bit+1<<" ";
			}
			cout<<"\n";
			return;
		}
	}
	cout<<"No\n";
}
int main(){
#ifndef SVK
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
#endif
	cin.tie(nullptr) -> sync_with_stdio(false);
	int c,T; cin>>c>>T;
	while(T--) solve();
	return 0;
}
