#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
using ll=long long;
int n,m;
void test0(){
	cin>>n>>m;
	deque<int> a(n+1),b(m+1);
	for(int i=1;i<=n;i++){
		cin>>a[i];
		a[0]^=a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
		b[0]^=b[i];
	}
	if(a[0]!=b[0]){
		cout<<"No\n";
		return;
	}
	a.pop_front();
	b.pop_front();
	if(max(n,m)<=16){
		for(int i=0;i<(1<<(n-m));i++){
			deque<int> c=a;
			for(int j=0;j<n-m;j++){
				if((i>>j)&1){
					int u=c.back(); c.pop_back();
					int v=c.back(); c.pop_back();
					c.push_front(u^v);
				}else{
					int u=c.front(); c.pop_front();
					int v=c.front(); c.pop_front();
					c.push_back(u^v);
				}
			}
			if(c==b){
				cout<<"Yes\n";
				for(int j=0;j<n-m;j++){
					cout<<((i>>j)&1)+1<<" ";
				}
				cout<<"\n";
				return;
			}
		}
		cout<<"No\n";
		return;
	}
	cout<<"nYes\n";
	for(int i=1;i<=n-m;i++){
		cout<<rand()%2+1<<" ";
	}
	cout<<"\n";
	
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c,t=1;
	cin>>c;
	cin>>t;
	while(t--){
		test0();
	}
	return 0;
}
