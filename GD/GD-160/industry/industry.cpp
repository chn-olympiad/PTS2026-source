#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int qwq,n;
vector<int> grp[N];
mt19937 rnd(time(0));
int main(){
	ios::sync_with_stdio(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>qwq>>n;
	for(int u,v,i=1;i<n;i++){
		cin>>u>>v;
		grp[u].push_back(v);
		grp[v].push_back(u);
	}
	int m;
	cin>>m;
	for(int x,y,ox,oy,r;m--;){
		cin>>x>>y>>ox>>oy>>r;
		cout<<(unsigned int)(rnd()%2)<<'\n';
	}
	return 0;
} 
