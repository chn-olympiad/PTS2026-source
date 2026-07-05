//30 pts

#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=205,K=3005;

ll c,t,n,k;
string s;

ll tot;
bool choose[N],ans[N];

inline bool check(ll x){
	
	bool sub=false;
	for(int i=1;i<=x-n+1;i++){
		
		for(int j=1;j<=n;j++){
			
			if(choose[i+j-1]!=s[j-1]-'0') break;
			if(j==n) sub=true;
		}
		
		if(sub) break;
	}
	
	if(!sub) return false;
	
	ll cnt=0;
	for(int i=1;i<=x;i++){
		
		for(int j=i;j<=x;j++){
			
			if(j-i>=n) break;
			if(choose[j]>s[j-i]-'0') break;
			else if(choose[j]<s[j-i]-'0'){
				
				cnt+=x-j+1;
				break;
			}
			else if(j-i<n-1) cnt++;
		}
	}
	
	return cnt==k;
}

inline void print(ll x){
	
	if(tot==0||x<tot){
		
		tot=x;
		for(int i=1;i<=x;i++) ans[i]=choose[i];
	}
	
	return;
}

inline void dfs1(ll x){
	
	if(x>n&&check(x-1)){
		
		print(x-1);
		return;
	}
	
	if(x==16) return;
	
	choose[x]=1;
	dfs1(x+1);
	
	choose[x]=0;
	dfs1(x+1);
	
	return;
}

inline void solve1(){
	
	tot=0;
	dfs1(1);
	
	if(!tot) cout<<"Impossible\n";
	
	else{
		
		for(int i=1;i<=tot;i++) cout<<ans[i];
		cout<<'\n';
	}
	
	return;
}

ll f[K],dp[K];
pair<ll,ll> from[K];

inline void solve2(){
	
	if(2*k<n*n-1){
		
		cout<<"Impossible\n";
		return;
	}
	
	for(int i=1;i<=k;i++) f[i]=(i-n>-1?f[i-1]+n-1:f[i-1]+i);
	
	memset(dp,0x3f,sizeof dp);
	for(int i=1;i<=k;i++) from[i]={0,0};
	
	dp[0]=0;
	for(int i=1;i<=k;i++){
		
		for(int j=f[i];j<=k;j++){
			
			if(dp[j-f[i]]+i+1<dp[j]){
				
				dp[j]=dp[j-f[i]]+i+1;
				from[j]={j-f[i],i};
			}
		}
	}
	
	if(dp[k]==0x3f3f3f3f3f3f3f3f) cout<<"Impossible\n";
	else{
		
		for(int i=k;i;i=from[i].first){
			
			for(int op=1;op<=from[i].second;op++) cout<<0;
			if(from[i].first!=0) cout<<1;
		}
		cout<<'\n';
	}
	
	return;
}

int main(){
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	
	cin>>c>>t;
	while(t--){
		
		cin>>n>>k>>s;
		
		if(c>=0&&c<=3) solve1();
		else if(c>=4&&c<=6) solve2();
		else cout<<"This is too hard meaw QAQ\n";
	}
	
	return 0;
}
