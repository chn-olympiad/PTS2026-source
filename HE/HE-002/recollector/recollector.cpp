#include<bits/stdc++.h>
#define ll long long 
//#define int long long
#define lep(a,b,c) for(int a=(b);a<=(c);a++)
using namespace std;
const int N=5050;
const ll P=998244353;
ll read() {
	ll x=0;short f=1;char c=getchar();
	while(c<'0'||c>'9') { if(c=='-')f=-1;c=getchar(); }
	while(c>='0'&&c<='9') { x=x*10+c-'0';c=getchar(); }
	return x*f; 
}
bool MB_1;

ll Fm(ll a,ll b){ll s=1;while(b){if(b&1)s=s*a%P;a=a*a%P;b>>=1;}return s;}
int cid,T,n,iv[N];
vector<int > b[N];

int f[N][N],d[N][N],g[N],ans;
int sz[N];
bitset<N > vs,vs2;

vector<int > yx[N],fz,up,zt;
inline void add(int &x,int y) { x=(x+y)%P; }

void DP(int p,int fat) {
	for(int i:b[p]) if(i^fat) DP(i,p);
	if(b[p].size()==1) { yx[p].push_back(1),sz[p]=1,d[p][1]=1;return ; }
	sz[p]=0;f[p][0]=1;
	for(int e:b[p]) if(e^fat) {
		lep(i,0,sz[p]) f[p][i]=0;
		f[p][0]=1;
		fz.clear();fz.push_back(0);
		for(int i:b[p]) if(i^fat&&i^e) {
			up.clear();
			for(int j:fz) for(int z:yx[i]) {
				if(!vs[j+z]) up.push_back(j+z),vs[j+z]=1;
			}
			for(int j:up) g[j]=0,vs[j]=0;
			for(int j:fz) for(int z:yx[i]) {
				g[j+z]=(1ll*g[j+z]+1ll*f[p][j]*d[i][z])%P;
			}
			for(int j:up) f[p][j]=g[j];
			swap(fz,up);
		}
		int res=0;
		for(int j:fz) for(int z:yx[e]) {
			int bs=1ll*z*iv[z+j]%P,xs=1ll*f[p][j]*d[e][z]%P;
			d[p][z]=(1ll*d[p][z]+1ll*xs*bs)%P;
			res=(1ll*res+1ll*xs*(1-bs))%P;
		}
		ans=(1ll*ans+1ll*res*sz[e])%P;
		
	}
	sz[p]=0;
	for(int e:b[p]) if(e^fat) sz[p]+=sz[e];
	sz[p]++;
	for(int i=sz[p];i>=1;i--) d[p][i]=d[p][i-1];
	d[p][0]=0;
	lep(i,1,sz[p]) if(d[p][i]) yx[p].push_back(i);
}
int get(int x,int y) { return x*Fm(y,P-2)%P; }

bool MB_2;

signed main() {
//	cerr<<fabs(&MB_1-&MB_2)/1024/1024<<"MB\n";
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>cid>>T;
	lep(i,0,5000) iv[i]=Fm(i,P-2);
	while(T--) {
		cin>>n;
		vs.reset(),vs2.reset();
		lep(i,1,n) b[i].clear(),yx[i].clear();
		lep(i,1,n) lep(j,0,n) f[i][j]=d[i][j]=0;
		lep(i,1,n-1) {
			int x=read(),y=read();
			b[x].push_back(y),b[y].push_back(x);
		}
		ans=0;
		DP(1,0);
		ans=(ans%P+P)%P;
		cout<<ans<<'\n';
	}
	return 0;
}
