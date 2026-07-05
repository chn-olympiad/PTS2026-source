#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pll pair<ll,ll>
#define mkp make_pair
#define A first
#define B second
using namespace std;
const int N=1e5+10,mod=998244353;
ll c,t,n,K,ans[N],dp[N],pre[N];
string s;
ll check(ll x){
	for(int i=0;i<(1<<x);i++){
		ll cnt=0;
		bool flag=0;
		for(int j=0;j<x;j++){
			for(int k=j;k<x;k++){
				if(k-j==n) break;
				if((i&(1<<k))&&s[k-j]=='0') break;
				else if(!(i&(1<<k))&&s[k-j]=='1'){
					cnt+=x-k;
					break;
				}
				if(k-j!=n-1) cnt++;
				else flag=1;
			}
			
		}
		if(cnt==K&&flag) return i;
	}
	return -1;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>K>>s;
		if(c==1||c==2||c==3){
			bool flag=0;
			for(int len=1;len<=15;len++){
				ll res=check(len);
				if(res!=-1){
					for(int i=0;i<len;i++){
						if(res&(1<<i)) cout<<1;
						else cout<<0;
					}
					cout<<'\n';
					flag=1;
					break;
				}
			}
			if(!flag) cout<<"Impossible"<<'\n';
		}
		else if(c==4||c==5||c==6){
			ll now=0;
			if(K<n*(n-1)/2+n-1){
				cout<<"Impossible"<<'\n';
				continue;
			}
			memset(dp,0x3f,sizeof(dp));
			dp[0]=-1;
			for(int i=1;i<n;i++){
				now+=i;
				for(int j=now;j<=K;j++){
					if(dp[j]>dp[j-now]+i+1){
						dp[j]=dp[j-now]+i+1;
						pre[j]=j-now;
					}
				}
			}
			for(int j=now+n-1;j<=K;j++){
				for(int k=1;now+k*(n-1)<=j;k++){
					if(dp[j]>dp[j-now-k*(n-1)]+n+k){
						dp[j]=dp[j-now-k*(n-1)]+n+k;
						pre[j]=j-now-k*(n-1);
					}
				}
			}
			while(K){
				for(int i=1;i<=dp[K]-dp[pre[K]]-1;i++){
					cout<<0;
				}
				K=pre[K];
				if(K!=0) cout<<1;
			}
			cout<<'\n';
		}
		else cout<<"Impossible"<<'\n';
	}
	return 0;
}
/*1 5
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
