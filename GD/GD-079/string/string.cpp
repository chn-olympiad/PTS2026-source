#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll MAXN=200,MAXK=3000,inf=0x3f3f3f3f3f3f3f;
ll CASE,n,k;
string s;
ll dp[MAXK+5],frm[MAXK+5],ans=16;
char u[MAXN+5],opt[MAXN+5];
ll check(ll h){
	if(h<n) return 0;
	bool fl=true;
	ll tot=0;
	for(ll i=1;i<=h;i++){
		ll zt=1;
		for(ll j=1;i+j-1<=h&&zt!=2;j++){
			if(zt==1){
				if(j==n+1) zt=2;
				if(u[i+j-1]<s[j]) zt=0;
				else if(u[i+j-1]>s[j]) zt=2;
			}
			if(zt==0||(zt==1&&j<n))	tot++;
			if(zt==1&&j==n) fl=false;
		}
	}
	if(fl) return 0;
	return tot;
}
void dfs(ll h){
	ll num=check(h-1);
	if(num==k){
		ans=h-1;
		for(ll i=1;i<=h-1;i++) opt[i]=u[i];
		return ;
	}
	if(num>k) return ;
	if(h<=ans-1){
		u[h]='0';
		dfs(h+1);
		u[h]='1';
		dfs(h+1);
	}
}
void work(){
	cin>>n>>k>>s;s='0'+s;ans=16;
	if(CASE>=4&&CASE<=6){
		ll cs=n*(n+1)/2-1;
		if(k<cs||(n==1&&k!=0)) cout<<"Impossible\n";
		else if(n==1) cout<<"0\n";
		else{
			for(ll i=1;i<=n;i++) cout<<"0";
			k-=cs;
			for(ll i=1;i<=k;i++) dp[i]=inf,frm[i]=inf;
			dp[0]=0;
			for(ll i=1;i<n;i++){
				ll nw=i*(i+1)/2;
				for(ll j=nw;j<=k;j++){
					if(dp[j]>dp[j-nw]+i+1){
						dp[j]=dp[j-nw]+i+1;
						frm[j]=i;
					}
				}
			}
			ll ni=inf,nk=inf,nans=inf;
			for(ll i=0;k>=0;i++){
				if(dp[k]+i+n<nans){
					nans=dp[k]+i+n;
					ni=i;
					nk=k;
				}
				k-=(n-1);
			}
			for(ll i=1;i<=ni;i++) cout<<"0";
			while(nk>0){
				cout<<"1";
				for(ll i=1;i<=frm[nk];i++) cout<<"0";
				ll nw=frm[nk]*(frm[nk]+1)/2;
				nk-=nw;
			}
			cout<<"\n";
		}
	}
	else{
		dfs(1);
		if(ans>15) cout<<"Impossible\n";
		else{
			for(ll i=1;i<=ans;i++) cout<<opt[i];
			cout<<"\n";
		} 
	} 
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ll t;
	cin>>CASE>>t;
	while(t--) work();
	return 0;
}
