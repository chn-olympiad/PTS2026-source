#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline ll read(){
	ll c=0,f=1; char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		c=(c<<1)+(c<<3)+(ch^48);
		ch=getchar();
	}
	return c*f;
}
inline void write(ll x){
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar('0'+x%10);
}
const ll N=259;
const ll BASE=131;
const ll MOD=1e9+7;
ll n,m;
ll a[N],b[N];
ll hshB;
ll q[N*3],l,r;
ll res[N];
bool flag;
void dfs(ll p){
	if(flag) return;
	if(p==n-m+1){
		ll curhsh=0;
		for(ll i=l;i<=r;i++){
			curhsh=curhsh*BASE%MOD+q[i];
			if(curhsh>=MOD) curhsh-=MOD;
		}
		if(curhsh==hshB){
			puts("Yes");
			for(ll i=1;i<=n-m;i++){
				write(res[i]),putchar(' ');
			}
			puts("");
			flag=1;
			return;
		}
		return;
	}
	res[p]=1;
	ll tmpa=0,tmpb=0;
	q[r+1]=q[l]^q[l+1];
	tmpa=q[l],tmpb=q[l+1];
	q[l]=0,q[l+1]=0;
	l+=2,r++;
	dfs(p+1);
	l-=2,r--;
	q[l]=tmpa,q[l+1]=tmpb;
	q[r+1]=0;
	if(flag) return;

	res[p]=2;
	q[l-1]=q[r-1]^q[r];
	tmpa=q[r-1],tmpb=q[r];
	q[r-1]=q[r]=0;
	l--,r-=2;
	dfs(p+1);
	l++,r+=2;
	q[r-1]=tmpa,q[r]=tmpb;
	q[l-1]=0;
	if(flag) return;
}
void solve(){
	n=read(),m=read();
	for(ll i=1;i<=n;i++){
		a[i]=read();
	}
	for(ll i=1;i<=m;i++){
		b[i]=read();
	}

	if(m==1){
		ll x=0;
		for(ll i=1;i<=n;i++){
			x^=a[i];
		}
		if(x==b[1]){
			puts("Yes");
			for(ll i=1;i<=n-m;i++){
				write(1),putchar(' ');
			}
			puts("");
		}
		else{
			puts("No");
		}
		return;
	}
	hshB=0;
	for(ll i=1;i<=m;i++){
		hshB=hshB*BASE%MOD+b[i];
		if(hshB>=MOD) hshB-=MOD;
	}
	for(ll i=1;i<=n;i++){
		q[i+n]=a[i];
	}
	l=n+1,r=n+n;
	flag=0;
	dfs(1);
	for(ll i=0;i<=3*n;i++) q[i]=0;
	for(ll i=0;i<=n;i++) res[i]=0;
	if(flag){
		return;
	}
	puts("No");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ll c=read(),T=read();
	while(T--){
		solve();
	}
	return 0;
}