#include<bits/stdc++.h>
#define psb push_back
#define fi first
#define se second
#define endl '\n'
using namespace std;
const int N=1e5+5;
int cas,n,m,s,t,ox,oy,r,d[N];
vector<int> g[N];
void solve1(){
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		d[u]++,d[v]++;
	}
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>cas>>n;
	if(cas==1)solve1();
	
	return 0;
}
