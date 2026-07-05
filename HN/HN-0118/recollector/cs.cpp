#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e3+5,mod=998244353;
int dp[N][N],f[N][N],dep[N];
int inv[N];
//  dp/f i j 表示 i 节点的重链长度为 j P/E
vector<int>c[N];
int a[N],tp;
int n,x,y,C;
void add(int &x,int b){
	(x+=b)%=mod;
}
int Pow(int a,int b){
	int cnt=1,num=a;
	while(b){
		if(b&1) cnt=cnt*num%mod;
		num=num*num%mod;
		b>>=1;
	}
	return cnt;
}


void work(){
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>x>>y;
		c[x].push_back(y);
		c[y].push_back(x);
	}
	dfs(1,0);
	cout<<ans;

}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T;
	for(int i=1;i<=1500;i++)
		inv[i]=Pow(i,mod-2);

	cin>>C>>T;
	while(T--){
		work();
	}
	return 0;
}
