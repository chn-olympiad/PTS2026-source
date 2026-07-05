#include<iostream>
#include<algorithm>
#include<vector>
#include<cstring>
#include<deque>
using namespace std;
bool bg;
int c,t;
int n,m;
int a[250],b[250];
vector<int> v;
bool check(deque<int> &dq){
	for(int i=1;i<=m;i++){
		if(dq[i-1]!=b[i]){
			return 0;
		}
	}
	cout<<"Yes\n";
	for(auto &i:v)cout<<i<<' ';
	cout<<"\n";
	return 1;
}
bool dfs(deque<int> &dq){
	if(dq.size()==m)return check(dq);
	int aa=dq.front();
	dq.pop_front();
	int bb=dq.front();
	dq.pop_front();
	dq.push_back(aa^bb);
	v.push_back(1);
	if(dfs(dq))return 1;
	v.pop_back();
	dq.pop_back();
	dq.push_front(bb);
	dq.push_front(aa);
	aa=dq.back();
	dq.pop_back();
	bb=dq.back();
	dq.pop_back();
	dq.push_front(aa^bb);
	v.push_back(2);
	if(dfs(dq))return 1;
	v.pop_back();
	dq.pop_front();
	dq.push_back(bb);
	dq.push_back(aa);
	return 0;
}
bool ed;
int main(){
//	cout<<abs(&bg-&ed)<<'\n'; 
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	if(c==3){
		while(t--){
			cin>>n>>m;
			int ans=0;
			for(int i=1;i<=n;i++){
				cin>>a[i];
				ans^=a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			if(b[1]==ans){
				cout<<"Yes\n";
				for(int i=1;i<n;i++)cout<<1<<' ';
				cout<<'\n';
			}
			else{
				cout<<"No\n";
			}
		}
		return 0;
	}
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int j=1;j<=m;j++){
			cin>>b[j];
		}
		if(n-m>=30){
			puts("No");
			continue;
		}
		deque<int> dq(a+1,a+n+1);
		if(!dfs(dq)){
			cout<<"No\n";
		}
		vector<int>().swap(v);
	}
	return 0;
}
