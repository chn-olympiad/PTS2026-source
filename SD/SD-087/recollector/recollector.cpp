#include<bits/stdc++.h>
#define ll long long
#define fir first
#define sec second
using namespace std;

inline int read(){
	int s=0,k=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-') k=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		s=(s<<3)+(s<<1)+(c^48);
		c=getchar();
	}
	return s*k;
}

const int N=5005,mod=998244353;
int siz[N],n,head[N],cnt,upd[N],dwn[N];
ll inv[N];
pair<ll,ll>f[N][N],g[N],h[N];
struct edge{
	int v,nxt;
}e[N<<1];

ll Mod(ll x){return x>=mod?x-mod:x;}
void Add(ll &x,ll y){x=Mod(x+y);}

void add(int u,int v){
	e[++cnt]={v,head[u]};
	head[u]=cnt;
}

ll ksm(ll a,ll b){
	ll t=1;
	for(;b;b>>=1,a=a*a%mod)
		if(b&1) t=t*a%mod;
	return t;
}

pair<ll,ll> operator * (pair<ll,ll> a,pair<ll,ll> b){
	return {(a.fir*b.sec+a.sec*b.fir)%mod,a.sec*b.sec%mod};
}

pair<ll,ll> operator + (pair<ll,ll> a,pair<ll,ll> b){
	return {Mod(a.fir+b.fir),Mod(a.sec+b.sec)};
}

pair<ll,ll> operator - (pair<ll,ll> a,pair<ll,ll> b){
	return {Mod(a.fir+mod-b.fir),Mod(a.sec+mod-b.sec)};
}

pair<ll,ll> operator / (pair<ll,ll> a,pair<ll,ll> b){
	pair<ll,ll> c;
	ll inc=ksm(b.sec,mod-2);
	c.sec=a.sec*inc%mod;
	c.fir=Mod(a.fir+mod-c.sec*b.fir%mod)*inc%mod;
	return c;
}

void solve(pair<ll,ll>A[],pair<ll,ll>B[],pair<ll,ll>C[],int L,int R,int u,int v){
	int p=L-u,q=R-v;
//	cout<<L<<' '<<R<<' '<<u<<' '<<v<<' '<<p<<' '<<q<<endl;
//	for(int i=L;i<=R;i++) cout<<A[i].fir<<' '<<A[i].sec<<endl;
//	for(int i=u;i<=v;i++) cout<<B[i].fir<<' '<<B[i].sec<<endl;
	for(int i=p;i<=q;i++){
		int k=i-p+L;
		C[i]=A[k];
		for(int j=u+1;j<=v&&k-j>=p;j++){
			C[i]=C[i]-B[j]*C[k-j];
//			cout<<i<<' '<<j<<' '<<i-j<<endl;
		}
		C[i]=C[i]/B[u];
	}
//	if(R==6){
//	C[2]=A[4]/B[2];
//	C[3]=(A[5]-C[2]*B[3])/B[2];
//		
//	}
//	for(int i=p;i<=q;i++) cout<<C[i].fir<<' '<<C[i].sec<<endl;
//	cout<<endl<<endl;
}

void dfs(int x,int fa){
	siz[x]=1;
	for(int i=head[x],v;i;i=e[i].nxt){
		v=e[i].v;
		if(v==fa) continue;
		dfs(v,x);
		siz[x]+=siz[v];
	}
	if(siz[x]==1){
		upd[x]=dwn[x]=1;
		f[x][1]={0,1};
		return ;
	}
	int UPD=0,DWN=0;
	g[0]={0,1};
//	cout<<x<<"::\n";
	for(int i=head[x],v;i;i=e[i].nxt){
		v=e[i].v;
		if(v==fa) continue;
		for(int i=DWN+dwn[v];i<=UPD+upd[v];i++) h[i]={0,0};
		for(int i=DWN;i<=UPD;i++)
			for(int j=dwn[v];j<=upd[v];j++){
				h[i+j]=h[i+j]+g[i]*f[v][j];
//				cout<<i<<' '<<j<<' '<<g[i].fir<<' '<<g[i].sec<<' '<<f[v][j].fir<<' '<<f[v][j].second<<endl;
			}
		DWN+=dwn[v];UPD+=upd[v];
		for(int i=DWN;i<=UPD;i++) g[i]=h[i];
//		cout<<DWN<<' '<<UPD<<endl;
//		for(int i=DWN;i<=UPD;i++) printf("%lld %lld\n",g[i].fir,g[i].sec);
	}
//	if(x==1){
//		cout<<DWN<<' '<<UPD<<endl;
//		for(int i=DWN;i<=UPD;i++) printf("%lld %lld\n",g[i].fir,g[i].sec);
//		h[2]=g[4]/f[2][2];
//		cout<<h[2].fir<<' '<<h[2].sec<<endl;
//		h[3]=(g[5]-f[2][2]*f[2][3])/f[2][2];
//		cout<<h[3].fir<<' '<<h[3].sec<<endl;
//		cout<<"DFSDFSDFSDF\n\n\n";
//	}	
	upd[x]=0;dwn[x]=n+1;
	for(int i=head[x],v;i;i=e[i].nxt){
		v=e[i].v;
		if(v==fa) continue;
		dwn[x]=min(dwn[x],dwn[v]+1);
		upd[x]=max(upd[x],upd[v]+1);
		solve(g,f[v],h,DWN,UPD,dwn[v],upd[v]);
		int l=DWN-dwn[v],r=UPD-upd[v];
//		if(x==1){
//			cout<<v<<'A';
//			for(int i=l;i<=r;i++) printf("%lld %lld\n",h[i].fir,h[i].sec);
//		}
		for(int A=l;A<=r;A++)
			for(int B=dwn[v];B<=upd[v];B++){
				ll w=inv[A+B]*B%mod;
				pair<ll,ll>p={(h[A].fir+h[A].sec*(siz[x]-siz[v]-1))%mod,h[A].sec},q={f[v][B].fir*w%mod,f[v][B].sec*w%mod};
				f[x][B+1]=f[x][B+1]+p*q;
			}
	}
//	cout<<dwn[x]<<' '<<upd[x]<<endl;
//	for(int i=dwn[x];i<=upd[x];i++) printf("%lld %lld\n",f[x][i].fir,f[x][i].sec);
}

void solve(){
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		add(u,v);add(v,u);
	}
	dfs(1,0);
	ll ans=0;
	for(int i=dwn[1];i<=upd[1];i++) Add(ans,f[1][i].fir);
	for(int i=1;i<=n;i++)
		for(int j=dwn[i];j<=upd[i];j++) f[i][j]={0,0};
	for(int i=1;i<=n;i++) head[i]=0;
	cnt=0;
	printf("%lld\n",ans);
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1]=1;
	for(int i=2;i<N;i++) inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	int ID=read(),T=read();
	while(T--) solve();
	return 0;
}

