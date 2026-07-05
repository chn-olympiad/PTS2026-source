#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=5005,mod=998244353;
int Tid,T,n,x,y,head[N],tot,f[N][N],g[N],h[N];
int siz[N],mxd[N],jc[N],inv[N],tag[N],p[N][N],gp[N],hp[N];
vector<int> v[N];
struct Edge{int nxt,ver;}e[N<<1];
inline void add(int u,int v){e[++tot]={head[u],v},head[u]=tot;}
ll qpow(ll a,int b){
	ll ans=1;
	while(b){
		if(b&1)	ans=ans*a%mod;
		a=a*a%mod,b>>=1;
	}
	return ans;
}
vector<int> merge(vector<int> x,vector<int> y){
	vector<int> v;int sx=x.size(),sy=y.size(),i=0,j=0;
	while(i<sx&&j<sy){
		if(x[i]<y[j])	v.emplace_back(x[i++]);
		else	v.emplace_back(y[j++]);
	}
	while(i<sx)	v.emplace_back(x[i++]);
	while(j<sy)	v.emplace_back(y[j++]);
	v.erase(unique(v.begin(),v.end()));
	return v;
}
int tag2[N],g2[N],gp2[N];
void dfs(int x,int fr){
	int sz=0;vector<int> pos;v[x].clear(),mxd[x]=siz[x]=1;
	for(int i=head[x];i;i=e[i].nxt)if(e[i].ver!=fr)dfs(e[i].ver,x);
	int deg=0;
	for(int i=head[x];i;i=e[i].nxt)if(e[i].ver!=fr){
		mxd[x]=max(mxd[x],mxd[e[i].ver]+1),siz[x]+=siz[e[i].ver];
		if(!pos.empty()){
			memset(h,0,sz+mxd[e[i].ver]+1<<2);
			memset(hp,0,sz+mxd[e[i].ver]+1<<2);
			memset(tag,0,sz+mxd[e[i].ver]+1<<2);
			for(auto j:pos)for(auto k:v[e[i].ver]){
				h[j+k]=(h[j+k]+1ll*(g[j]+1ll*(f[e[i].ver][k]+siz[e[i].ver])*gp[j])%mod*p[e[i].ver][k])%mod;
				hp[j+k]=(hp[j+k]+1ll*gp[j]*p[e[i].ver][k])%mod,tag[j+k]=1;
			}
			sz+=mxd[e[i].ver],memcpy(g,h,sz+1<<2),memcpy(gp,hp,sz+1<<2),pos.clear();
			for(int i=0;i<=sz;i++)if(tag[i])pos.emplace_back(i);
		}else{
			sz=mxd[e[i].ver],pos=v[e[i].ver];
			for(auto j:pos){
				g[j]=1ll*p[e[i].ver][j]*(f[e[i].ver][j]+siz[e[i].ver])%mod;
				gp[j]=p[e[i].ver][j];
			}
		}
		deg++;
	}
	memcpy(tag2,tag,sizeof(tag)),memset(tag,0,sizeof(tag));
	memcpy(g2,g,sizeof(g)),memcpy(gp2,gp,sizeof(gp));
	for(int i=head[x];i;i=e[i].nxt)if(e[i].ver!=fr){
		int y=e[i].ver,mnl=v[y].front(),szv=v[y].size(),mxs=sz-mxd[y];
		memset(h,0,mxs+1<<2);vector<int> res;memset(hp,0,mxs+1<<2);
		if(deg==1)	res.resize(1,0),h[0]=0,hp[0]=1;
		else{
			memcpy(g,g2,sizeof(g)),memcpy(gp,gp2,sizeof(gp));
			int fir=pos.front()-mnl,resi=qpow(p[y][mnl],mod-2);
			for(int j=fir;j<=mxs;j++){
				bool flag=1;
				for(auto k:v[y])	flag&=(gp[j+k]!=0);
				if(!flag)	continue;
				int rst=g[j+mnl],rstp=gp[j+mnl];hp[j]=1ll*rstp*resi%mod;
				h[j]=(1ll*rst*resi%mod-1ll*hp[j]*(f[y][mnl]+siz[y])%mod)%mod;
				for(auto k:v[y]){
					g[j+k]=(g[j+k]-1ll*(h[j]+1ll*(f[y][k]+siz[y])*hp[j])%mod*p[y][k])%mod;
					gp[j+k]=(gp[j+k]-1ll*hp[j]*p[y][k])%mod;
				}
				res.emplace_back(j);
			}
			for(auto j:res)	h[j]=(h[j]+mod)%mod,hp[j]=(hp[j]+mod)%mod;
		}
		for(auto d:v[y])for(auto j:res){
			int nwp=1ll*d*inv[d+j]%mod*p[y][d]%mod;
			f[x][d+1]=(f[x][d+1]+1ll*(h[j]+1ll*f[y][d]*hp[j])%mod*p[y][d]%mod*d%mod*inv[d+j])%mod;
			p[x][d+1]=(p[x][d+1]+1ll*hp[j]*nwp)%mod,tag[d+1]=1;
		}
	}
	for(int i=1;i<=mxd[x];i++)if(tag[i])v[x].emplace_back(i);
	if(v[x].empty())	f[x][1]=0,p[x][1]=1,v[x].emplace_back(1);
	for(auto j:v[x])	f[x][j]=1ll*f[x][j]*qpow(p[x][j],mod-2)%mod;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>Tid>>T,jc[0]=inv[0]=1;
	for(int i=1;i<=5000;i++)	jc[i]=1ll*jc[i-1]*i%mod;
	for(int i=1;i<=5000;i++)	inv[i]=qpow(i,mod-2);
	while(T--){
		cin>>n,memset(head,0,sizeof(head)),tot=0;
		memset(f,0,sizeof(f)),memset(p,0,sizeof(p));
		for(int i=1;i<n;i++)	cin>>x>>y,add(x,y),add(y,x);
		dfs(1,0);int ans=0;
		for(int i=1;i<=n;i++)ans=(ans+1ll*p[1][i]*f[1][i])%mod;
		cout<<ans<<'\n';
	}
	return 0;
}
