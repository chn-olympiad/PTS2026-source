#include<bits/stdc++.h>
#define mk(x,y) make_pair(x,y)
#define ll long long
using namespace std;
ll id,T,n,k;
char c[210];
ll a[210],b[210];
bool check(ll len){
	ll cnt=0;
	bool ok=false;
	string now="";
	for(ll i=1;i<=n;i++) now+=a[i]+'0';
	for(ll l=1;l<=len;l++){
		string comp="";
		for(ll r=l;r<=len;r++){
			comp+=b[r]+'0';
			if(comp<now) cnt++;
			if(comp==now) ok=true;
			if(cnt>k) return false;
		}
	}
	return (cnt==k)&&ok;
}
bool f;
void dfs(ll now,ll len){
	if(f) return;
	if(now>len){
		if(check(len)){
			f=true;
			for(ll i=1;i<=len;i++) printf("%lld",b[i]);
			printf("\n");
		}
		return;
	}
	b[now]=0;
	dfs(now+1,len);
	b[now]=1;
	dfs(now+1,len);
}
ll sum(ll x){
	ll mx=min(n-1,x);
	ll all=(x+x+1-mx)*mx/2;
	return all;
}
ll F[2010],G[2010];
pair<ll,pair<ll,ll> > fr[2][2010];
void findans(ll id,ll sum){
	if(fr[id][sum].first==0) for(ll i=1;i<=fr[id][sum].second.first;i++) printf("0");
	else{
		findans(fr[id][sum].second.second,fr[id][sum].first);
		printf("1");
		for(ll i=1;i<=fr[id][sum].second.first;i++) printf("0");
	}
}
void solve2(){
	if(n==1){
		if(k==0) printf("0\n");
		else printf("Impossible\n");
		return;
	}
	for(ll i=0;i<=k;i++) F[i]=G[i]=1e9;
	//F未满足 G已满足 
	F[0]=-1;
	for(ll i=1;i<=k;i++){
		for(ll j=1;sum(j)<=i;j++){
			ll cnt=sum(j);
			ll valF=1+F[i-cnt]+j;
			ll valG=1+G[i-cnt]+j;
			if(valF<F[i]){
				F[i]=valF;
				fr[0][i]=mk(i-cnt,mk(j,0));
			}
			if(valG<G[i]){
				G[i]=valG;
				fr[1][i]=mk(i-cnt,mk(j,1));
			}
			if(j>=n&&valF<G[i]){
				G[i]=valF;
				fr[1][i]=mk(i-cnt,mk(j,0));
			}
		}
	}
	if(G[k]==1e9) printf("Impossible\n");
	else /*printf("%lld\n",G[k]),*/findans(1,k),printf("\n");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&id,&T);
	while(T--){
		scanf("%lld%lld",&n,&k);
		scanf("%s",c+1);
		for(ll i=1;i<=n;i++) a[i]=c[i]-'0';
		if(id<=3){//特殊性质A 15pts 
			f=false;
			for(ll len=n;len<=15;len++){
				dfs(1,len);
				if(f) break;
			}
			if(!f) printf("Impossible\n");			
		}
		else if(id<=6) solve2();//特殊性质B 15pts
	}
	return 0;
}
