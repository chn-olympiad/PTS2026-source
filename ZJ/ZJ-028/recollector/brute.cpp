#include<bits/stdc++.h>
#define ll long long
#define eb emplace_back
using namespace std;
const ll _=5005,M=998244353;
ll qp(ll x,ll y=M-2){ll z=1;for(;y;y>>=1,x=x*x%M)if(y&1)z=z*x%M;return z;}
ll ID,N,n,s,a[_][_],b[_],c[_],sz[_],h[_];vector<ll>E[_];
void p1(ll x,ll fa){
	sz[x]=h[x]=1;
	for(ll y:E[x])if(y!=fa)p1(y,x),sz[x]+=sz[y],h[x]=max(h[x],h[y]+1);
	ll n=0,m,t,k,v,i,j;
	t=0;for(ll y:E[x])if(y!=fa)t++;
	if(!t){a[x][1]=1;return;}
	memset(b,0,sizeof(b));b[0]=1;
	for(ll y:E[x])if(y!=fa){
		m=h[y];
		for(i=n+m;~i;i--)for(b[i]=0,j=min(m,i);j;j--)
			(b[i]+=b[i-j]*a[y][j])%=M;
		n+=m;
	}
	for(ll y:E[x])if(y!=fa){
/*if(x==1&&y==2){
	n=4;b[0]=b[1]=0;b[2]=b[4]=1;b[3]=2;
	m=2;a[y][0]=0;a[y][1]=a[y][2]=1;
	memcpy(c,b,sizeof(c));
	for(t=0;t<=m&&!a[y][t];t++);
	v=qp(a[y][t]);
cout<<"t="<<t<<" v="<<v<<'\n';
	for(i=0;i<=n-m;i++){
		k=c[i+t]*v%M;
		for(j=t;j<=m;j++)(c[i+j]-=k*a[y][j])%=M;
cout<<i<<"   "<<k<<"  ";for(j=0;j<=n;j++)cout<<c[j]<<" \n"[j==n];
		c[i]=k;
	}
;	cout<<"A*B: ";for(i=0;i<=n;i++)cout<<b[i]<<" \n"[i==n];
;	cout<<"A: ";for(i=0;i<=m;i++)cout<<a[y][i]<<" \n"[i==m];
;	cout<<"B: ";for(i=0;i<=n-m;i++)cout<<c[i]<<" \n"[i==n-m];
	for(k=0,j=t;j<=m;j++){
		for(v=i=0;i<=n-m;i++)(v+=j*qp(j+i)%M*c[i])%=M;
		(v*=a[y][j])%=M;
		k+=v;a[x][j+1]+=v;
	}
	(s+=(M+1-k)*sz[y])%=M;
	continue;
}*/
		m=h[y];
		memcpy(c,b,sizeof(c));
		for(t=0;t<=m&&!a[y][t];t++);
		v=qp(a[y][t]);
		for(i=0;i<=n-m;i++){
			k=c[i+t]*v%M;
			for(j=t;j<=m;j++)(c[i+j]-=k*a[y][j])%=M;
			c[i]=k;
		}
		for(k=0,j=t;j<=m;j++){
			for(v=i=0;i<=n-m;i++)(v+=j*qp(j+i)%M*c[i])%=M;
			(v*=a[y][j])%=M;
			k+=v;a[x][j+1]+=v;
		}
		(s+=(M+1-k)*sz[y])%=M;
	}
	for(i=0;i<=n;i++)a[x][i]%=M;
}
void P(){
	memset(a,0,sizeof(a));memset(h,0,sizeof(h));
	cin>>n;ll x,y,i;
	for(s=i=0;i<=n;i++)E[i].clear();
	for(i=1;i<n;i++)cin>>x>>y,E[x].eb(y),E[y].eb(x);
	p1(1,0);
// cout<<"---\n";
// for(x=1;x<=n;x++)for(cout<<"a["<<x<<"]: ",i=1;i<=h[x];i++)cout<<(a[x][i]+M)%M<<" \n"[i==h[x]];
	cout<<(s%M+M)%M<<'\n';
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>ID>>N;while(N--)P();
}