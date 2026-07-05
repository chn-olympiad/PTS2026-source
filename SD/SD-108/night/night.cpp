#include<bits/stdc++.h>
using namespace std;
const int N = 255;
int a[N],b[N];
vector<int> ans;
deque<int> now,ed;
bool q; 
bool dfs(){
	if(now==ed) return true;
	if(now.size()<2||now.size()<=ed.size()) return false;
	int a,b;
	a = now.front();
	now.pop_front();
	b = now.front();
	now.pop_front();
	now.push_back(a^b);
	ans.push_back(1);
	if(dfs()) return true;
	now.pop_back();
	now.push_front(b);
	now.push_front(a);
	a = now.back();
	now.pop_back();
	b = now.back();
	now.pop_back();
	now.push_front(a^b);
	ans.back() = 2;
	if(a!=1||!q) if(dfs()) return true;
	ans.pop_back();
	now.pop_front();
	now.push_back(b);
	now.push_back(a);
	return false;
}
//bool dfs2(){
//	if(now==ed) return true;
//	if(now.size()<3||now.size()<=ed.size()) return false;
//	int a,b,c;
//	a = now.back();
//	now.pop_back();
//	b = now.back();
//	now.pop_back();
//	c = now.back();
//	now.pop_back();
//	ans.push_back(1);
//	if(dfs2()) return true;
//	if(now.size()>=1){
//		now.back()^=a^b^c;
//		ans.back() = 2;
//		if(dfs2()) return true;
//		now.back()^=a^b^c;
//	}
//	ans.pop_back();
//	now.push_back(c);
//	now.push_back(b);
//	now.push_back(a);
//	return false;
//}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	int c,t;
	cin>>c>>t;
	while(t--){
		ans.clear();
		ed.clear();
		now.clear();
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		int suma = 0,sumb = 0;
		for(int i=1;i<=n;i++) suma^=a[i];
		for(int i=1;i<=m;i++) sumb^=b[i];
		if(suma!=sumb){
			cout<<"No\n";
			continue;
		}
		for(int i=1;i<=n;i++) now.push_back(a[i]);
		for(int i=1;i<=m;i++) ed.push_back(b[i]);
		q = (7<=c&&c<=9);
		if(dfs()){
			cout<<"Yes\n";
			for(auto& i : ans) cout<<i<<' ';
			cout<<'\n';
			continue;
		}
		else cout<<"No\n";
	}
	
	return 0;
}
