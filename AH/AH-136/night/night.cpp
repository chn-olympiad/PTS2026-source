#include<bits/stdc++.h>
using namespace std;
int n,m,c,t;
int a[255],b[255];
int seq[255];
deque<int>h;
bool judge(){
	h.clear();
	for(int i=1;i<=n;i++) h.push_back(a[i]);
	for(int i=1;i<=n-m;i++){
		if(seq[i]==1){
			int u=h.front(); h.pop_front();
			int v=h.front(); h.pop_front();
			h.push_back(u^v);
		}else{
			int u=h.back(); h.pop_back();
			int v=h.back(); h.pop_back();
			h.push_front(u^v);
		}
	}
	for(int i=1;i<=m;i++) if(h[i-1]!=b[i]) return false; return true;
}
bool dfs(int k){
	if(k>n-m){
		if(judge()) return 1;
		return 0;
	}
	seq[k]=1;
	if(dfs(k+1)) return 1;
	if(c!=3){
		seq[k]=2;
		if(dfs(k+1)) return 1;
	}
	return 0;
}
int main(){
	freopen("night.in","r",stdin); freopen("night.out","w",stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(dfs(1)){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<seq[i]<<' ';
			}cout<<'\n';
		}else{
			cout<<"No\n";
		}
	}
	return 0;
}