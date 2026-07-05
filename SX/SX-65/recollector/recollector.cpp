#include <bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353,N=5010;
ll n,fa[N],pre[N],w[N][2],l[N],ans,ansson,t[N];
struct node{
	ll u,v,ne;
}a[N];
ll fastpow(ll a, ll b) {
	ll res=1;
	while(b) {
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res%mod;
}
void dfs1(ll x) {
	if(pre[x]==0) {
        l[x]=1;
        return ;
	}
	ll len=0;
	for(ll i=pre[x]; i; i=a[i].ne) {
		dfs1(a[i].v);
		len+=l[a[i].v];
		l[x]=max(l[x],l[a[i].v]);
	}
	l[x]++;
	ll ny=fastpow(len,mod-2);
	for(ll i=pre[x]; i; i=a[i].ne) {
		w[a[i].v][0]=(l[a[i].v])*ny%mod;
		w[a[i].v][1]=(len-l[a[i].v])*ny%mod;
	}
}
void answer(ll x, ll sum, ll num) {
	if(x==1) {
		if(sum==1) sum=0;
		ansson+=sum*num%mod;
		return ;
	}
    answer(fa[x],sum*w[x][0]%mod,num);
    answer(fa[x],sum*w[x][1]%mod,num+1);
}
void dfs2(ll x) {
	answer(x,1,0);
	ans+=ansson%mod;
	ans%=mod;
	if(pre[x]==0) return ;
	for(ll i=pre[x]; i; i=a[i].ne) {
		ansson=0;
		dfs2(a[i].v);
	}
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
    ll C,T;
    cin>>C>>T;
    while(T--) {
    	ans=0;
        scanf("%lld",&n);
        for(ll i=1; i<=n; i++) pre[i]=l[i]=fa[i]=w[i][0]=w[i][1]=t[i]=0;
        for(ll i=1; i<n; i++) {
        	scanf("%lld %lld",&a[i].u,&a[i].v);
            a[i].ne=pre[a[i].u];
        	pre[a[i].u]=i;
        	fa[a[i].v]=a[i].u;
        	t[a[i].u]++;
		}
        ll o=1;
		for(ll i=1; i<=n; i++) {
			if(t[i]>1){
				o=0;
				break;
			}
		}
		if(o) {
			printf("0\n");
            continue;
        }
        dfs1(1);
	    dfs2(1);
	    printf("%lld\n",ans%mod);
	}
    return 0;
}