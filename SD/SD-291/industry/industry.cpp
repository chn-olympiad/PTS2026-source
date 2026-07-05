#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<int> G[1000010];
int size[1000010];
void dfs(int x,int fa) {
	for (auto i:G[x]) {
		//cout<<x<<" "<<i<<endl;
		if (i==fa||i==x) {
			continue;
		}
		dfs(i,x);
		size[x]+=size[i];
	}
}
bool cmp(int a,int b) {
	return a>b;
}
signed main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int cjx;
	cin>>cjx;
	int n;
	cin>>n;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	int m;
	cin>>m;
	for (int i=1;i<=m;i++) {
		for (int i=1;i<=n;i++) {
			size[i]=1;
		}
		int s,t,x,y,r;
		cin>>s>>t>>x>>y>>r;
		dfs(s,0);
		int cnt=size[t];
		sort(size+1,size+1+n,cmp);
		if (size[r]<=cnt) {
			cout<<"1";
		}
		else cout<<"0";
		cout<<endl;
	}
	return 0;
}
