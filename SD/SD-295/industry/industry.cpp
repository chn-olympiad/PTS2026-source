#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+10;
vector<int>graph[MAXN];
struct S{
	int x,y;
	string str;
};
void dfs(int p,int cnt){
	
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	int n;
	cin>>n;
	for(int i=0;i<n;i++){
		int u,v;
		cin>>u>>v;
		graph[u].push_back(v);
		graph[v].push_back(u);
	}
	int TAT;
	cin>>TAT;
	while(TAT--){
		int s,t,o_x,o_y,r;
		cin>>s>>t>>o_x>>o_y>>r;
		for(int i=1;i<=n;i++){
			dfs(i,1);
		}
		cout<<0<<"\n";
	}
	return 0;
}
 
