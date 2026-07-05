#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=210,M=2010,inf=1e10;
ll n,k,dp[M],path[M];
char s[N],ss[N];
string s1,s2,s3;
bool dfs(ll u,ll len){
	if(u>len){
		bool flag=0;
		s2="";
		for(ll i=1;i<=len;i++) s2+=ss[i];
		for(ll i=0;i<=len-n;i++){
			bool flag1=0;
			for(ll j=i;j<i+n;j++){
				if(s2[j]!=s1[j-i]){
					flag1=1;
					break;
				}
			}
			if(!flag1){
				flag=1;
				break;
			}
		}
		ll ans=0;
		if(!flag) return false;
		for(ll i=0;i<len;i++){
			s3="";
			for(ll j=i;j<len;j++){
				s3+=s2[j];
				if(s3<s1) ans++;
				else break;
			}
		}
		return ans==k;
	}
	ss[u]='0';
	if(dfs(u+1,len)) return true;
	ss[u]='1';
	if(dfs(u+1,len)) return true;
	return false;
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	ll C,T;
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>(s+1);
		s1="",s2="",s3="";
		for(ll i=1;i<=n;i++){
			s1+=s[i];
		}
		if(C<=3){
			bool flag=0;
			for(ll i=n;i<=15;i++){
				if(dfs(1,i)){
					cout<<s2<<"\n";
					flag=1;
					break; 
				}
			}
			if(!flag) cout<<"Impossible\n";
		}else if(C<=6){
			ll cnt=0;
			memset(dp,0x3f,sizeof dp);
			dp[0]=0;
			for(ll i=1;i<n;i++){
				cnt+=i;
				for(ll j=k;j>=cnt;j--){
					if(dp[j-cnt]+1+i<dp[j]){
						dp[j]=dp[j-cnt]+1+i;
						path[j]=i;
					}
				}
			}
			cnt=0;
			for(ll i=1;i<=n;i++){
				s2="";
				for(ll j=i;j<=n;j++){
					s2+=s[j];
					if(s1>s2) cnt++;		
					else break;
				}
			}
			if(k<cnt) cout<<"Impossible\n";
			else if(k==cnt){
				cout<<(s+1)<<"\n";
			}else{
				k-=cnt;
				ll ttmp=k,ans=dp[k],kc=0;
				for(ll i=1;;i++){
					k-=n-1;
					if(k<0) break;
					if(i+dp[k]<ans){
						ans=i+dp[k];
						kc=i;
					}
				}
				if(ans>inf) cout<<"Impossible\n";
				else{
					cout<<(s+1);
					k=ttmp;
					for(ll i=1;i<=kc;i++) cout<<'0',k-=n-1;
					while(k){
						cout<<'1';
						cnt=0;
						for(ll i=1;i<=path[k];i++) cout<<'0',cnt+=i;
						k-=cnt;
					}
					cout<<"\n";
				}
			}
		}
	}	
}
