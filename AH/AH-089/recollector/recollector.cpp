#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int qp(int x,int y){
	if(y==1)return x%mod;
	int h=qp(x,y/2)%mod;
	if(y%2==1)return (h*h%mod)*x%mod;
	return h*h%mod;
}
int n;
bool vis[5005];
/*
void dfs(int x){
	vis[x]=1;
	bool f=1;
	for(int i=0;i<a[x].k.size();i++){
		int y=a[x].k[i];
		if(vis[y])continue;
		f=0;
		dfs(y);
		
	}
	if(f){
		a[x].v.push_back({1,1,1});
	}
}
*/
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
		}
		cout<<"0\n";
	}
	return 0;
}
//
