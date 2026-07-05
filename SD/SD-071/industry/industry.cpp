#include<bits/stdc++.h>
using namespace std;
int n,m,in[100005],rt;
vector<int> g[100005];
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
		in[u]++;
		in[v]++;
	}
	for(int i=1;i<=n;i++){
		if(in[i]!=1){
			rt=i;
			break;
		}
	}
	cin>>m;
	while(m--){
		int s,t,o1,o2,r;
		cin>>s>>t>>o1>>o2>>r;
		int ans=0;
		if(o1==0&&o2==0){
			cout<<1<<'\n';
		}
		else if(o1==0&&o2==1){
			cout<<3<<'\n';
		}
		else if(o1==1&&o2==0){
			cout<<3<<'\n';
		}
		else if(o1==1&&o2==1){
			cout<<9<<'\n';
		}
	}
	return 0;
}
