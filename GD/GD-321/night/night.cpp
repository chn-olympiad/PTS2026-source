#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=754;
ll c,t,n,m,l,r,a[N],b[N];
bool flag;
vector<ll> ans;
bool check(){
	for(int i=l;i<=r;i++){
		if(a[i]!=b[i-l+1]){
			return false;
		}
	}
	return true;
}
void dfs(ll cur){
	if(cur<=m){
		if(check()){
			flag=true;
			cout<<"Yes\n";
			for(int i=0;i<ans.size();i++){
				cout<<ans[i]<<' ';
			}
			cout<<'\n';
		}
		return;
	}
	ll tmp=a[r+1];
	a[++r]=a[l]^a[l+1];
	l+=2;
	ans.push_back(1);
	dfs(cur-1);
	ans.pop_back();
	if(flag){
		return;
	}
	a[r--]=tmp;
	l-=2;
	tmp=a[l-1];
	a[--l]=a[r]^a[r-1];
	r-=2;
	ans.push_back(2);
	dfs(cur-1);
	ans.pop_back();
	if(flag){
		return;
	}
	a[l++]=tmp;
	r+=2;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		if(c>=1&&c<=2){
			l=m+1;
			r=l+n-1;
			for(int i=l;i<=r;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			flag=false;
			dfs(n);
			if(!flag){
				cout<<"No\n";
			}
		}else if(c==3){
			ll num=0;
			for(int i=1;i<=n;i++){
				cin>>a[i];
				num^=a[i];
			}
			cin>>b[1];
			if(num==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=m;i++){
					cout<<"1 ";
				}
				cout<<'\n';
			}else{
				cout<<"No\n";
			}
		}else{
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			cout<<"No\n";
		}
	}
	return 0;
}
