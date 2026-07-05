#include<bits/stdc++.h>
using namespace std;
#define ll long long
//bool f1;
const ll N=1007,mod=998244353;
struct node{
	ll y,w;
};
vector<ll>v[N];
ll tr[N*4][N],a[N*2],f[N][N],p[N][N],tmp[N],b[N],c[N],d[N],dep[N];
ll n,m,k,q,cnt,opt,res,sum,ans,tot,mx=-1e9,l,r,mid,x,y,z;
ll qpow(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1)ans=ans*a%mod;
		b>>=1,a=a*a%mod;
	}
	return ans;
}
void merge(ll a[],ll b[]){
//	for(ll i=0;i<=n;i++)cout<<a[i]<<" ";cout<<"\n";
//	for(ll i=0;i<=n;i++)cout<<b[i]<<" ";cout<<"\n";
	for(ll i=n;i>=0;i--){
		tmp[i]=0;
		for(ll j=0;j<=i;j++)tmp[i]=(tmp[i]+a[j]*b[i-j]%mod)%mod;
	}
}
void bt(ll x,ll l,ll r){
	if(l==r){//cout<<x<<" "<<b[l]<<" : ";
		for(ll i=0;i<=n;i++)tr[x][i]=p[b[l]][i];//,cout<<tr[x][i]<<" ";cout<<"\n";
		return;
	}
	ll mid=(l+r)>>1;
	bt(2*x,l,mid),bt(2*x+1,mid+1,r),merge(tr[2*x],tr[2*x+1]);//cout<<x<<" "<<b[l]<<" : ";
	for(ll i=0;i<=n;i++)tr[x][i]=tmp[i];//,cout<<tr[x][i]<<" ";cout<<"\n";
}
void qry(ll x,ll l,ll r,ll ql,ll qr){
	if(ql>qr)return;
	if(ql<=l&&qr>=r){
		merge(c,tr[x]);
		for(ll i=0;i<=n;i++)c[i]=tmp[i];
		return;
	}
	ll mid=(l+r)>>1;
	if(ql<=mid)qry(2*x,l,mid,ql,qr);
	if(qr>mid)qry(2*x+1,mid+1,r,ql,qr);
}
void dfs1(ll x,ll fa){
	ll son=0,pos=0;
	for(ll y:v[x]){
		if(y==fa)continue;
		son++,dfs1(y,x),dep[x]=max(dep[x],dep[y]+1);
	}
	if(!son)return p[x][1]=dep[x]=1,void();
	for(ll y:v[x]){
		if(y==fa)continue;
		b[++pos]=y;
	}
	bt(1,1,pos);
	for(ll i=1;i<=pos;i++){
		ll y=b[i];
		for(ll j=0;j<=n;j++)c[j]=0;
		c[0]=1,qry(1,1,pos,1,i-1),qry(1,1,pos,i+1,pos);
//		cout<<y<<": ";
//		for(ll j=0;j<=n;j++)cout<<c[j]<<" ";
//		cout<<"\n";
		for(ll j=1;j<=dep[y];j++){
			for(ll k=0;k<=n;k++){
				ll cnt=p[y][j]*c[k]%mod*j%mod*a[k+j]%mod;
				d[y]=(d[y]+cnt)%mod,p[x][j+1]=(p[x][j+1]+cnt)%mod;
				//cout<<y<<" "<<j<<" "<<k<<" "<<p[y][j]<<" "<<c[k]<<" "<<a[k+j]<<" "<<cnt<<"\n";
			}
		}
	}
}
void dfs2(ll x,ll fa,ll sum){
	ans=(ans+sum)%mod;//cout<<sum<<"\n";
	for(ll y:v[x]){
		if(y!=fa)dfs2(y,x,(sum+d[y])%mod);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0),cout.tie(0),ios::sync_with_stdio(0);
	for(ll i=1;i<=1e4;i++)a[i]=qpow(i,mod-2);
	cin>>q>>q;
	while(q--){
		cin>>n,ans=0;
		for(ll i=1;i<=n;i++){
			v[i].clear(),dep[i]=d[i]=0;
			for(ll j=1;j<=n;j++)p[i][j]=f[i][j]=0;
		}
		for(ll i=1;i<n;i++)cin>>x>>y,v[x].push_back(y),v[y].push_back(x);
		dfs1(1,0);
		for(ll i=1;i<=n;i++)d[i]=(1-d[i]+mod)%mod;
		dfs2(1,0,0);
		cout<<ans<<"\n";
	}
//	bool f2;
//	cout<<&f2<<" "<<&f1<<(&f2-&f1)/1024/1024;
	return 0;
}
/*
0 5
3
1 2
1 3
6
1 2
1 3
2 4
2 5
3 6
9
1 2
1 3
2 4
2 5
5 6
3 7
3 8
8 9
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
