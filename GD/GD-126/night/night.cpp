#include<bits/stdc++.h>
using namespace std;
struct sol1{
	int n,m;
	deque<int> a,b;
	vector<int> op;
	int ok;
	void dfs(){
		if(a==b){
			ok=1;
			cout<<"Yes\n";
			for(int i:op){
				cout<<i<<" ";
			}
			cout<<"\n";
		}
		if(ok) return;
		if((int)a.size()==1) return;
		deque<int> mem=a;
		// op1
		int res=0;
		for(int i=1;i<=2;i++){
			res^=a.front();
			a.pop_front();
		}
		a.push_back(res);
		op.push_back(1);
		dfs();
		a=mem;
		op.pop_back();
		// op2
		res=0;
		for(int i=1;i<=2;i++){
			res^=a.back();
			a.pop_back();
		}
		a.push_front(res);
		op.push_back(2);
		dfs();
		a=mem;
		op.pop_back();
	}
	void mian(){
		cin>>n>>m;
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
		dfs();
		if(!ok) cout<<"No\n";
	}
};
struct sol2{
	int n,m,a[2010],b[2010];
	void mian(){
		cin>>n>>m;
		int res=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			res^=a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(b[1]==res){
			cout<<"Yes\n";
			for(int i=1;i<=n-1;i++){
				cout<<"1 ";
			}
			cout<<"\n";
		}
		else{
			cout<<"No\n";
		}
	}
};
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int cs,ct;
	cin>>cs>>ct;
	while(ct--){
		if(0<=cs&&cs<=2){
			sol1 t{};
			t.mian();
		}
		if(cs==3){
			sol2 t{};
			t.mian();
		}
		else{
			cout<<"No\n";
		}
	}
}
