#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
ll c,T,n,k,len,sum2[200005],dp[200005],g[200005];
int s[205],s2[200005],ans[200005];
void dfs(int dep){
	ll sum=0;
	for(int i=1;i<dep;i++){
		for(int j=i;j<dep;j++){
			if(s[j-i+1]<s2[j])break;
			if(s2[j]<s[j-i+1]){
				sum+=(dep-j);
				break;
			}
			if(j-i+1>=n)break;
			sum++;
		}
	}
	bool f2=0;
	for(int i=1;i<dep;i++){
		bool f=1;
		if(i+n-1>=dep)break;
		for(int j=i;j<=i+n-1;j++){
			if(s2[j]!=s[j-i+1])f=0;
		}
		if(f)f2=1;
	}
	if(sum==k&&f2&&dep-1<len){
		len=dep-1;
		for(int i=1;i<dep;i++)ans[i]=s2[i];
	}
	if(dep==16)return;
	s2[dep]=1;
	dfs(dep+1);
	s2[dep]=0;
	dfs(dep+1);
}
void solve(){
	cin >>n>>k;
	string s3;
	cin >>s3;
	len=998244353;
	for(int i=1;i<=n;i++)s[i]=s3[i-1]-'0';
	bool f2=1,f3=1;
	for(int i=1;i<=n;i++){
		if(s[i])f2=0;
		if(!s[i])f3=0;
	}
	if(f2){
		for(int i=1;i<=n;i++){
			sum2[i]=sum2[i-1]+i;
		}
		sum2[n]--;
		if(sum2[n]>k||n==1){
			cout <<"Impossible\n";
			return;
		}
		dp[0]=0;
		for(int i=1;i<=2*n;i++){
			dp[i]=998244353;
			for(int j=1;j<=2*n;j++){
				if(sum2[j]>i)break;
				if(dp[i-sum2[j]]+j+1<dp[i]){
					dp[i]=dp[i-sum2[j]]+j+1;
					g[i]=j;
				}
			}
		}
		int k2=0;
		for(int i=0;i<=(k-sum2[n])/(n-1);i++){
			if((k-sum2[n])-i*(n-1)>2*n)continue;
			int sum4=n+i+dp[(k-sum2[n])-i*(n-1)];
			if(sum4<len){
				len=sum4;
				k2=i;
			}
		}
		for(int i=1;i<=n;i++)cout <<0;
		for(int i=1;i<=k2;i++)cout <<0;
		int pos=(k-sum2[n])-k2*(n-1);
		while(pos){
			cout <<1;
			for(int i=1;i<=g[pos];i++)cout <<0;
			pos=pos-sum2[g[pos]];
		}
		cout <<"\n";
		return;
	}
	dfs(1);
	if(len==998244353){
		cout <<"Impossible\n";
		return;
	}
	for(int i=1;i<=len;i++)cout <<ans[i];
	cout <<"\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >>c>>T;
	while(T--){
		solve();
	}
}
