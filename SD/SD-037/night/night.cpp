#include<iostream>
#include<cstdio>
#include<deque>
using namespace std;
int c,t,n,m;
int a[255],b[255];
deque<int>q,tmp;
bool chk(int op){
	q=tmp;
	for(int i=1;i<=n;i++){
		q.push_back(a[i]);
	}
	for(int i=0;i<n-m;i++){
		if((op>>i)&1){
			int a=q.back();
			q.pop_back();
			int b=q.back();
			q.pop_back();
			q.push_front(a^b);
		}else{
			int a=q.front();
			q.pop_front();
			int b=q.front();
			q.pop_front();
			q.push_back(a^b);
		}
	}
	for(int i=1;i<=m;i++){
		if(q.front()!=b[i]){
			return 0;
		}
		q.pop_front();
	}
	cout<<"Yes\n";
	for(int i=0;i<n-m;i++){
		cout<<(((op>>i)&1)+1)<<" ";
	}
	cout<<'\n';
	return 1;
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	if(n<=16){
		for(int op=0;op<(1<<(n-m));op++){
			if(chk(op)){
				return ;
			}
		}
		cout<<"No\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		solve();
	}
	return 0;
}
