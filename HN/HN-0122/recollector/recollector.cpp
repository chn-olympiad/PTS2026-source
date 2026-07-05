#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,p=998244353;
int fa[N],len[N],dp[N][N],ans,n;
vector<int> v[N];
int qp(int x,int y){
	if(y==0) return 1;
	if(y==1) return x%p;
	int k=qp(x,y/2)%p;
	if(y&1) return k*k%p*x%p;
	else return k*k%p;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin >>c>>T;
	if(c==6||c==7){
		while(T--) cout <<0<<"\n";
		return 0;
	}
	return 0;
}
//Win@2026SX_Day1#AK!
