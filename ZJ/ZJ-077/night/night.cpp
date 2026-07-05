#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,ccx,t,m,a[255],b[255];
bool flag;
vector<int>c;
vector<int>p,ans;
void d(){
	c.resize(n+1);
	for(int i=1;i<=n;i++)c[i]=a[i];
	for(auto oo:p){
		if(oo==1){
			int u=((c[1])^(c[2]));
			c.erase(c.begin()+1),c.erase(c.begin()+1);c.push_back(u);
		}else{
			int u=((c[(int)c.size()-1])^(c[(int)c.size()-2]));
			c.erase(c.begin()+(int)c.size()-1);c.erase(c.begin()+(int)c.size()-1);
			c[0]=u;c.push_back(0);
			for(int i=c.size()-1;i>=1;i--)c[i]=c[i-1];
		}
	}
}
void dfs(int u){
	if(u==n-m+1){d();
		bool flg=true;
		for(int i=1;i<=m;i++)if(c[i]!=b[i]){flg=false;break;}
		if(flg)ans=p,flag=true;return;
	}
	p.push_back(1);
	dfs(u+1);
	p.pop_back();
	p.push_back(2);
	dfs(u+1);
	p.pop_back();
}
void solve(){
	cin>>n>>m;int o=0,kk=0;
	for(int i=1;i<=n;i++)cin>>a[i],o=(o^(a[i]));
	for(int i=1;i<=m;i++)cin>>b[i],kk=(kk^b[i]);
	if(m==1){
		if(o==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<"1 ";cout<<'\n';
		}else cout<<"No\n";
		return;
	}
	if(ccx>=7&&ccx<=11){
		if((n-m)%3!=0)return void(cout<<"No\n");
		int u=(n-m)/3;
		if(3+u*4>n)return void(cout<<"No\n");
		if(o==kk){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<1<<' ';cout<<'\n';
		}else cout<<"No\n";
		return;
	}
	if(ccx<=2){
		ans.clear();
		flag=false;dfs(1);
		if(flag){
			cout<<"Yes\n";
			for(auto oo:ans)cout<<oo<<' ';cout<<'\n';
		}else cout<<"No\n";return;
	}
	if(o==kk){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<1<<' ';cout<<'\n';
	}else cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(nullptr);
	cin>>ccx>>t;
	while(t--)solve();
}
