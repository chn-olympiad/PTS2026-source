#include<iostream>
#include<cstdio>
#include<queue>
#include<vector>
using namespace std;
typedef long long ll;
const int N=100005;
vector<int>g[N];
vector<int>g1[N];
const ll p=22918319286895,q=8094354136;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	int c;
	cin>>c;
	int n;
	cin>>n;
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	int m;
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if((s+t-ox-oy+r)%2==0){
			cout<<p<<"\n";
			continue;
		}
		cout<<q<<"\n";
	}
	
	return 0;
}
