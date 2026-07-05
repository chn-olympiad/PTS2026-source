#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N=2e2+5;
const int P=998244353;
ll Tid,T;
ll n,k;
char s[N];

ll binpow(ll a,ll b){
	ll res=1;
	while (b){
		if (b&1) res=res*a%P;
		a=a*a%P;
		b>>=1;
	}
	return res;
}

void solve1(){
	ll cnt=0,flag=0;
	for (int l=1;l<=n;l++){
		for (int r=l;r<=n;r++){
			for (int i=l;i<=r;i++){
				if (s[i]>s[i-l+1]) {
					flag=1;
					break;
				}
			}
			if ((!flag)&&(r-l+1!=n)) {
				cnt++;
//				printf("cnt=%lld\nl=%lld r=%lld\n",cnt,l,r);
			}
			flag=0;
		}
	}
//	printf("cnt:%lld\n",cnt);
	if (cnt==k) printf("%s\n",s+1);
	else puts("Impossible");
}

void solve2(){
	if (n*(n+1)/2-1>k){
		puts("Impossible");
		return ;
	}
	k-=(n-1)*(n-2)/2;
	ll cnt=k/(n-1);
	if (k%(n-1)==0){
		for (int i=1;i<=cnt+n-2;++i) putchar('0');
		putchar('\n');
		return ;
	}
	else {
		k%=n-1;
	}
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&Tid,&T);
	while (T--){
		scanf("%lld%lld",&n,&k);
		scanf("%s",s+1);
		if (Tid>=1&&Tid<=3){
			solve1();
			continue;
		}
		if (Tid>=4&&Tid<=6){
			solve2();
			continue;
		}
	}
	return 0;
}
