#include<bits/stdc++.h>
using namespace std;
int n,m,fl;
vector<int>a,b,ans;
void dfs(vector<int>&a,vector<int>&mov){
	if(fl)return;
	if(a.size()==m){
		if(a==b){
			fl=1;
			ans=mov;
		}
		return;
	}
	vector<int>tmp=a;
	int x=(a[0]^a[1]);
	a.erase(a.begin());
	a.erase(a.begin());
	a.push_back(x);
	mov.push_back(1);
	dfs(a,mov);
	a=tmp,mov.pop_back();
	x=(a[a.size()-1]^a[a.size()-2]);
	a.pop_back();
	a.pop_back();
	a.insert(a.begin(),x);
	mov.push_back(2);
	dfs(a,mov);
	a=tmp,mov.pop_back();
}
void mian(){
	cin>>n>>m;
	fl=0;
	ans.clear();
	a.clear();
	b.clear();
	for(int i=1;i<=n;i++){
		int x;
		cin>>x;
		a.push_back(x);
	}
	for(int i=1;i<=m;i++){
		int x;
		cin>>x;
		b.push_back(x);
	}
	vector<int>emp;
	dfs(a,emp);
	if(!fl)cout<<"No\n";
	else{
		cout<<"Yes\n";
		for(auto v:ans)cout<<v<<" ";
		cout<<endl;
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int testid,t;
	cin>>testid>>t;
	while(t--)mian();
	return 0;
}
