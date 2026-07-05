#include <bits/stdc++.h>
#define N 100010
using namespace std;
int a[N],b[N];
vector<int> ans,t;
deque<int> tmp;
int tag=0;int n,m;
void dfs(int k){
	if(k==n-m+1){
		if(tag) return;
		int cnt=1;
		bool f=1;
		while(!tmp.empty()){
			int num=tmp.front();
			tmp.pop_front();
			if(num!=b[cnt]) f=0;
			t.push_back(num);
			cnt++;
		}
		if(f==0){
			for(auto x:t){
				tmp.push_back(x);
			} 
			return;
		}
		tag=1;
		cout<<"Yes"<<'\n';
		for(auto x:ans) cout<<x<<' ';
		cout<<'\n';
		return;
	}
	int x,y;
	if(!tmp.empty()){
		x=tmp.front();tmp.pop_front();
	}
	else return;
	if(!tmp.empty()){
		y=tmp.front();tmp.pop_front();
	}
	else return;
	tmp.push_back(x^y);
	ans.push_back(1);
	dfs(k+1);
	ans.pop_back();
	if(!tmp.empty())
	tmp.pop_back();
	
	tmp.push_front(y);tmp.push_front(x);
	if(!tmp.empty()){
		x=tmp.back();tmp.pop_back();
	}
	else return;
	if(!tmp.empty()){
		y=tmp.back();tmp.pop_back();		
	}
	else return ;
	tmp.push_front(x^y);
	ans.push_back(2);
	dfs(k+1);
	if(!tmp.empty())
	tmp.pop_front();
	ans.pop_back();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		cin>>n;
		if(n==0){
			cout<<"No"<<'\n';
			continue;
		}
		cin>>m;
		for(int i=1;i<=n;i++) cin>>a[i],tmp.push_back(a[i]);
		for(int i=1;i<=m;i++) cin>>b[i];
		dfs(1);
		if(tag==0) cout<<"No"<<'\n';
		tmp.clear();
		ans.clear();
		t.clear();
		tag=0;
	}
	return 0;
}
