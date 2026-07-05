#include <bits/stdc++.h>
using namespace std;
int c,t;
int a[300], b[300];
vector <int> k;
int n, m;
bool check(){
	deque<int> p;
	for(int i=1; i<=n; i++){
		p.push_back(a[i]);
	}
	for(auto O: k){
		if(O==1){
			int A = p.front();
			p.pop_front();
			int b = p.front();
			p.pop_front();
			p.push_back(A^b);
		}else{
			int A = p.back();
			p.pop_back();
			int b = p.back();
			p.pop_back();
			p.push_front(A^b);
		}
	}
	int len = p.size();
	for(int i=1; i<=len; i++){
		int A = p.front();
			p.pop_front();
		if(A!=b[i]) return 0;
	}
	return 1;
}
bool ans=0;
void dfs(int num, int Up){
	if(num==Up||ans) return;
	for(int i=0; i<=1; i++){
		k.push_back(i);
		if(check()){
			cout<<"Yes\n";
			for(int j=0; j<k.size(); j++){
				if(j<k.size()-1) cout<<(k[j]==1?1:2)<<' ';
				else cout<<(k[j]==1?1:2);
			}
			cout<<'\n';
			ans=1;
		}
		dfs(num+1,Up);
		if(ans) return;
		k.pop_back();
	}
}
void Solve(){
	k.clear();
	cin>>n>>m;
	for(int i=1; i<=n; i++){
		cin>>a[i];
	}
	for(int i=1; i<=m; i++){
		cin>>b[i];
	}
	ans=0;
	if(check()){
		cout<<"Yes\n";
		for(int j=0; j<k.size(); j++){
			if(j<k.size()-1) cout<<(k[j]==1?1:2)<<' ';
			else cout<<(k[j]==1?1:2);
		}
//		for(auto O: k) cout<<O<<" ";
		cout<<'\n';
		ans=1;
	}
	dfs(0,n-m);
	if(!ans){
		cout<<"No\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	if(c==0||c==1||c==2){
		while(t--){
			Solve();
		}
	}
	if(c==3){
		while(t--){
			int ans=0;
			cin>>n>>m;
			for(int i=1; i<=n; i++){
				cin>>a[i];
				ans^=a[i];
			}
			int B;
			cin>>B;
			if(ans==B){
				cout<<"Yes\n";
				for(int i=1; i<n; i++){
					if(i<n-1)cout<<1<<' ';
					else cout<<1;
				}
				cout<<'\n';
			}else{
				cout<<"No\n";
			}
		}
	}
	return 0;
}