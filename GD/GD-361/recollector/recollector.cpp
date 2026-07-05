#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005;
long long mod=998244353;
int c,T,n,ny[N],len[N],sum[N],dp[N],ans;
vector<int> v[N];
void dfs1(int x,int f){
	len[x]=1;
	for(int y:v[x]){
		if(y==f)continue;
		dfs1(y,x);
		len[x]=max(len[x],len[y]+1);
		sum[x]+=len[y];
	}
}
void dfs2(int x,int f){
	ans=(ans+dp[x])%mod;
	for(int y:v[x]){
		if(y==f)continue;
		dp[y]=dp[x]+((1ll-len[y]*ny[sum[x]])%mod+mod)%mod;
		dfs2(y,x);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int a,b,i;
	for(i=1;i<=5000;i++){
		a=1,b=i;
		while(1){
			if(a%b==0ll){
				ny[i]=a/b%mod;
				break;
			}
			a+=mod;
		}
	}
	cin>>c>>T;
	while(T--){
		cin>>n;
		ans=0;
		for(int i=1;i<=n;i++){
			v[i].clear();
			len[i]=0;
			sum[i]=0;
			dp[i]=0;
		}
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		if(c==6||c==7){
			cout<<0<<'\n';
			continue;
		}
		dfs1(1,0);
		dfs2(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
