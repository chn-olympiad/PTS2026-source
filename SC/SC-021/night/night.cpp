#include<bits/stdc++.h>
#define int long long
#define pii  pair<int,int> 
#define pb emplace_back
using namespace std;
const int N=1e6+10;
int n,m;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T=1;
	cin>>c>>T;
	while(T--){
	  cin>>n>>m;
	  int sum1=0,sum2=0,x;
	  for(int i=1;i<=n;++i){
		cin>>x;
		sum1^=x;
	  }
	  for(int i=1;i<=m;++i){
		cin>>x;
		sum2^=x;
	  }
	  if(sum1==sum2)cout<<"YES\n\n";
	  else cout<<"NO\n";
	}
	return 0;
}
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000


0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/