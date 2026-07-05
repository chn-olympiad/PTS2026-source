#include<bits/stdc++.h>
using namespace std;
int c,T,s1,s2,n,m,a[255],b[255];
deque<int>q;
vector<int>as;
bool dfs(int x){
	if(x>n-m){
		for(int i=1;i<=m;i++){
			if(q.front()!=b[i]) return false;
			q.push_back(q.front());
			q.pop_front();
		}
		return true;
	}
	int a1=q.back();
	q.pop_back();
	int a2=q.back();
	q.pop_back();
	q.push_front(a1^a2);
	as.push_back(2);
	if(dfs(x+1)) return true;
	as.pop_back();
	q.pop_front();
	q.push_back(a2);
	q.push_back(a1);	
	a1=q.front();
	q.pop_front();
	a2=q.front();
	q.pop_front();
	q.push_back(a1^a2);
	as.push_back(1);
	if(dfs(x+1)) return true;
	q.pop_back();
	as.pop_back();
	q.push_front(a2);
	q.push_front(a1);

	return false;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin>>c>>T;
	while(T--){
		cin>>n>>m,s1=s2=0;
		as.clear();
		while(!q.empty()) q.pop_back();
		for(int i=1;i<=n;i++) cin>>a[i],s1^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i],s2^=b[i];
		if(c>2){
			cout<<"No\n";
		}else{
			for(int i=1;i<=n;i++) q.push_back(a[i]);
			if(dfs(1)){
				cout<<"Yes\n";
				for(int i=0;i<as.size();i++) cout<<as[i]<<" ";
				cout<<"\n";
			}else cout<<"No\n";
		}
	}
	return 0;
}
