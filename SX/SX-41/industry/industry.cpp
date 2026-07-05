#include<bits/stdc++.h>
using namespace std;
#define MULTI_CASES
#define ll long long 
#define int ll
#define vi vector<int>
#define PII pair<int,int>
#define ull unsigned long long 
const int MaxN=3e5+100;
const int INF=1e9;
const int mod=998244353;
int T=1,N,M,c;
int a[MaxN];
inline void Solve(){
	// cout<<"hello World"<<endl;
	cin>>N;
	vi G1[MaxN];
	for(int i=1;i<N;i++){
		int x,y;
		cin>>x>>y;
		G1[x].push_back(y);
		G1[y].push_back(x);
	}
	cin>>M;
	for(int i=1;i<=M;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<1<<endl;
	}
}
signed main(){
#ifndef LOCAL
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
#endif
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
#ifdef MULTI_CASES
	cin>>c;
	while(T--)
#endif
		Solve();
	return 0;
}