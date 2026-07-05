#include<bits/stdc++.h>
using namespace std;
#define ll long long
int n,m;
vector<int> a,b;
bool ok;
vector<int> oper(vector<int> a,int op){
	int k=a.size();
	if(op==1){
		for(int o:{0,1}){
			for(int i=0;i+1<a.size();i++) swap(a[i],a[i+1]);
		}
		a[k-2]^=a[k-1];
		a.pop_back();
	}else{
		a[k-2]^=a[k-1];
		a.pop_back();
		for(int i=a.size()-1;i>=1;i--) swap(a[i-1],a[i]);
	}
	return a;
}
void dfs(vector<int> a,int o){
	if(ok) return;
	if(a.size()==b.size()){
		if(a==b){
			cout<<"Yes\n";
			for(int i=n-m-1;i>=0;i--) cout<<(o>>i&1)+1<<" \n"[i==0];
			ok=true;
		}
		return;
	}
	dfs(oper(a,1),o<<1);
	dfs(oper(a,2),o<<1|1);
}
void solve(){
	cin>>n>>m;
	a.resize(n),b.resize(m);
	for(auto &i:a) cin>>i;
	for(auto &i:b) cin>>i;
	if(m==1){
		int x=0;
		for(int i:a) x^=i;
		if(x!=b[0]) cout<<"No\n";
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<1<<" \n"[i==n-m];
		}
		return;
	} 
	ok=false;
	dfs(a,0);
	if(!ok) cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	int c,T;cin>>c>>T;
	while(T--) solve();
}

