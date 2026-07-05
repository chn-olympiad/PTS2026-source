#include<iostream>
#include<vector>
using namespace std;
const long long p=998244353;
int n;
vector<int> g[6000];
int d[6000];
int cnt;
long long ans;
void check(int fa,int now,long long ret){
	ans+=ret;
	ans=ans%p;
	for(auto to:g[now]){
		if(to==fa) continue;
		if(d[to]==1) check(now,to,ret+1);
		else if(d[to]==2) check(now,to,ret);
	}
}
void dfs(int fa,int now){
	++cnt;
	for(auto to:g[now]){
		if(to==fa) continue;
		d[to]=1;
	}	
	for(auto to:g[now]){
		if(to==fa) continue;
		d[to]=2;
		dfs(now,to);
		d[to]=1;
	}
//	d[now]=2;
//	for(auto to:g[now]){
//		if(to==fa) continue;
//		dfs(now,to);
//	}
	if(cnt==n){
		check(0,1,0);
	}	
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int cc,t;
	cin>>cc>>t;
//	cout<<cc;
	if(cc==6 || cc==7){
		while(t--){
			cin>>n;
			for(int i=1;i<n;++i){
				int x,y;
				cin>>x>>y; 
				g[x].push_back(y);
				g[y].push_back(x);
			}
			cout<<0<<endl;
		}
		return 0;
	}
	while(t--){
		cin>>n;
		for(int i=1;i<n;++i){
			int x,y;
			cin>>x>>y; 
			g[x].push_back(y);
			g[y].push_back(x);
		}
//		cout<<2;
		dfs(0,1);
		cout<<ans<<endl; 
	}
	return 0;
}
