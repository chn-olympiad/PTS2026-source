#include<bits/stdc++.h>
#define rg register int
#define fo(i,l,r) for(rg i=(l);i<=(r);i++)
#define dfo(i,r,l) for(rg i=(r);i>=(l);i--)
#define fe(i,x) for(rg i=hd[x];i;i=nex[i])
#define frein freopen("in.txt","r",stdin)
#define freout freopen("out.txt","w",stdout)
#define fre(p) freopen(#p".in","r",stdin),freopen(#p".out","w",stdout)
#define vi vector<int>
#define eb emplace_back
#define pii pair<int,int>
#define fir first
#define sec second
#define mkp make_pair
#define db double
#define i8 __int128
#define ll long long
#define ull unsigned long long
using namespace std;
bool deb=1;
void ck(){cerr<<"\n";}
template<typename T,typename...R>void ck(T x,R...y){cerr<<x<<" ",ck(y...);}
template<typename T>void outa(int l,int r,T *a){if(deb){fo(i,l,r)cerr<<a[i]<<" ";cerr<<"\n";}}
#define Bz Bz_()
void Bz_(){if(deb){cerr<<"-------------------------------------------------------------------------\n";}}
#define mo 998244353
inline int ksm(int x,int y)
{
	int ans=1;
	while(y)
	{
		if(y&1)ans=1ll*ans*x%mo;
		x=1ll*x*x%mo,y>>=1;
	}return ans;
}
#define inc(x,y) (x+=y,x-=x>=mo?mo:0)
#define dec(x,y) (x-=y,x+=x<0?mo:0)
const int N=5005;
int Id,T,n,x,y,inv[N],t,ans;
vi ee[N],e[N];
void pre(int x,int fa)
{
	for(int y:ee[x])if(y!=fa)pre(y,x),e[x].eb(y);
}
int siz[N],sl[N],sr[N],f[N][N],g[N][N],v[N],vl[N][N],vr[N][N],hl[N][N],hr[N][N],h[N],hh[N],vv[N];
void dp(int x)
{
	int y,le=(int)e[x].size()-1;
	if(le==-1)f[x][1]=1;
	fo(o,0,le)dp(e[x][o]);
	siz[x]=0,h[0]=1,hl[0][0]=1,sl[0]=0;
	fo(o,0,le)
	{
		y=e[x][o];
		fo(i,0,siz[x])fo(j,0,siz[y])
		{
			inc(hh[i+j],1ll*h[i]*f[y][j]%mo);
			inc(vv[i+j],(1ll*v[i]*f[y][j]+1ll*g[y][j]*h[i])%mo);
		}
		siz[x]+=siz[y],sl[o+1]=siz[x];
		fo(i,0,siz[x])h[i]=hh[i],hh[i]=0,hl[o+1][i]=h[i],vl[o+1][i]=v[i];
	}
	fo(i,0,siz[x])h[i]=v[i]=0;
	siz[x]=0,h[0]=1,hr[le+2][0]=1,sr[le+2]=0;
	dfo(o,le,0)
	{
		y=e[x][o];
		fo(i,0,siz[x])fo(j,0,siz[y])
		{
			inc(hh[i+j],1ll*h[i]*f[y][j]%mo);
			inc(vv[i+j],(1ll*v[i]*f[y][j]+1ll*g[y][j]*h[i])%mo);
		}
		siz[x]+=siz[y],sr[o+1]=siz[x];
		fo(i,0,siz[x])h[i]=hh[i],hh[i]=0,hr[o+1][i]=h[i],vr[o+1][i]=v[i];
	}
	fo(i,0,siz[x])h[i]=v[i]=0;
	siz[x]++;
//	if(x==2)
//	{
//		fo(o,0,le+1){fo(i,0,2)cerr<<hl[o][i]<<" ";cout<<"\n";}
//		fo(o,1,le+2){fo(i,0,2)cerr<<hr[o][i]<<" ";cout<<"\n";}
//	}
	fo(o,0,le)
	{
		y=e[x][o];
		fo(i,0,sl[o])fo(j,0,sr[o+2])
		{
			inc(h[i+j],1ll*hl[o][i]*hr[o+2][j]%mo);
			inc(v[i+j],(1ll*vl[o][i]*hr[o+2][i]+1ll*vr[o+2][i]*hl[o][i])%mo);
		}
//		if(x==2)
//		{
//			Bz;
//			cerr<<o<<" "<<y<<" "<<sl[o]<<" "<<sr[o+2]<<"\n";
//			fo(i,0,2)cerr<<h[i]<<" ";cerr<<"\n";
//			fo(i,0,2)cerr<<v[i]<<" ";cerr<<"\n";
//		}
		fo(i,0,siz[x]-siz[y]-1)fo(j,0,siz[y])
		{
			t=1ll*h[i]*f[y][j]%mo*j%mo*inv[i+j]%mo;
			inc(f[x][j+1],t);
			inc(g[x][j+1],(1ll*v[i]*f[y][j]+1ll*g[y][j]*h[i]+1ll*t*(siz[x]-siz[y]-1))%mo);
		}
		fo(i,0,siz[x])h[i]=v[i]=0;
	}
	fo(o,0,le+2)sl[o]=sr[o]=0;
	fo(o,0,le+2)fo(i,0,siz[x])hl[o][i]=hr[o][i]=vl[o][i]=vr[o][i]=0;
//	cerr<<x<<"\n";
//	fo(i,0,3)cerr<<f[x][i]<<" ";cerr<<"\n";
//	fo(i,0,3)cerr<<g[x][i]<<" ";cerr<<"\n";
}
void solve()
{
	cin>>n;
	fo(i,0,n)h[i]=hh[i]=0,e[i].clear(),ee[i].clear();
	fo(i,1,n)fo(j,0,n+1)f[i][j]=g[i][j]=0;
	fo(i,2,n)cin>>x>>y,ee[x].eb(y),ee[y].eb(x);
	pre(1,0);
	dp(1);ans=0;
	fo(i,1,n)inc(ans,g[1][i]);
	cout<<ans<<"\n";
}
int main()
{
//	frein;
	fre(recollector);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>Id>>T;
	fo(i,0,5000)inv[i]=ksm(i,mo-2);
	while(T--)solve();
	return 0;
}




























