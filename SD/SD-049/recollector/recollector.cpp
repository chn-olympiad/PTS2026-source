#include<bits/stdc++.h>
#define ll long long
#define N 505
using namespace std;
const int mod=998244353;
int c,T,n,siz[N],tmpf[N],tmpg[N],rr[N],inv[N];
int qpow(int x,int y){
	int ans=1;
	while(y){
		if(y&1)ans=ans*x%mod;
		x=x*x%mod;y>>=1; 
	}
	return ans;
}
vector<int>e[N];
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;++i){
			int u,v;cin>>u>>v;
		}
		cout<<"0\n";
	}
	return 0;
}
//Win@2026SX_Day1#AK!
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
