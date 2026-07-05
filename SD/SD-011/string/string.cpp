#include<bits/stdc++.h>
#define ll long long
const ll N=1010;
using namespace std;
ll C,T,n,m,ans_len;
char s[N];
ll b[N],a[N];
bool xiao(ll l,ll r){
	if(r-l+1<n){
		for(ll i=l;i<=r;i++){
			ll j=i-l+1;
			if(a[i]<b[j])return true;
			if(a[i]>b[j])return false;
		}
		return true;
	}
	else{
		for(ll i=l;i<=r;i++){
			ll j=i-l+1;
			if(a[i]<b[j])return true;
			if(a[i]>b[j])return false;
		}
		return false;
	}
	return false;
}
bool check(ll len){
	ll FLAG=0;
	for(ll i=1;i+n-1<=len;i++){
		ll flag=0;
		for(ll j=1;j<=n;j++){
			if(b[j]!=a[i+j-1]){
				flag=1;
				break;
			}
		}
		if(!flag){
			FLAG=1;
			break;
		}
	}
	if(!FLAG)return false;
	ll sum=0;
	for(ll i=1;i<=len;i++){
		for(ll j=i;j<=len;j++){
			if(xiao(i,j))sum++;
			if(sum>m)return false;
		}
	}
	return (sum==m);
}
bool dfs(ll cnt,ll len){
	if(cnt==len+1){
		if(check(len)){
			ans_len=len;
			return true;
		}
		return false;
	}
	for(ll i=0;i<2;i++){
		a[cnt]=i;
		if(dfs(cnt+1,len))return true;
	}
	return false;
}
bool Solve(){
	for(ll i=n;i<=15;i++){
		if(dfs(1,i))return true;
	}
	return false;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	while(T--){
		scanf("%lld%lld%s",&n,&m,s+1);
		if(C>=1&&C<=3){
			for(ll i=1;i<=n;i++)b[i]=s[i]-'0';
			if(Solve()){
				for(ll i=1;i<=ans_len;i++)printf("%c",a[i]+'0');
				printf("\n");
			}
			else printf("Impossible\n");
			continue;
		}
		ll sum=n*(n+1)/2-1;
		if(m<sum){
			printf("Impossible\n");
			continue;
		}
		if(m==sum){
			printf("%s\n",s+1);
			continue;
		}
		ll flag=0;
		for(ll i=1;i<=n;i++){
			if(s[i]!='0')flag=1;
		}
		if(!flag&&(m-sum)%(n-1)==0){
			for(ll i=1;i<=n+(m-sum)/(n-1);i++)printf("0");
			printf("\n");
		}
		else printf("Impossible\n");
	}
	return 0;
}
