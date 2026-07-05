#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define mk make_pair
#define eb emplace_back
#define rep(i,l,r) for(int i=(l); i<=(r); ++i)
#define rep_(i,l,r) for(int i=(l); i>=(r); --i)
typedef long long lr;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef vector<int> vi;
constexpr int N=203,M=3030,K=77,NN=N*K*2*M/3*2,inf=16383;
int n,m,lim,s[N],bor[N],db[N][2],dx[N][2],dy[N][2],sy[N]; string S;
int id[N][K][2][M]; short a[NN]; short b[NN]; bitset<NN> c; short d[NN],e[NN];
int q[NN]; short f[NN]; int g[NN]; bitset<NN> h;
inline int F(int A,int B,int C,int D)
{
	if(A>n||B>lim||D>m) return 0;
	return id[A][B][C][D];
}
void Solve()
{
	cin>>n>>m>>S;
	rep(i,0,n-1) s[i]=S[i]^48;
	for(int i=1,j=0; i<n; ++i)
	{
		while(j&&s[i]!=s[j]) j=bor[j];
		if(s[i]==s[j]) ++j;
		bor[i+1]=j;
	}
	rep(i,0,n)
		rep(x,0,1)
		{
			int ii=i;
			while(ii&&(ii==n||s[ii]!=x)) ii=bor[ii];
			if(s[ii]==x) ++ii;
			db[i][x]=ii;
			ii=i,dx[i][x]=dy[i][x]=0;
			while(1)
			{
				if(ii==n) dy[i][x]+=n-1;
				else if(s[ii]!=x) dx[i][x]+=(x<s[ii]),dy[i][x]+=ii;
				if(!ii) break;
				ii=bor[ii];
			}
		}
	rep(i,0,n)
	{
		int ii=i; sy[i]=0;
		while(1)
		{
			if(ii==n) sy[i]+=n-1;
			else sy[i]+=ii;
			if(!ii) break;
			ii=bor[ii];
		}
	}
	lim=1;
	while((lim+1)*(lim+1+1)/2<=m) ++lim;
	int ct=0;
	rep(i,0,n)
		rep(j,0,lim)
			rep(k,0,1)
			{
				int L=j*(j+1)/2;
				rep(l,L,m) id[i][j][k][l]=++ct,a[ct]=i,b[ct]=j,c[ct]=k,d[ct]=l,e[ct]=l+sy[i];
			}
	rep(i,1,ct) f[i]=inf;
	int hd=1,tl=0;
	f[1]=0,q[++tl]=1;
	while(hd<=tl)
	{
		int u=q[hd++];
		if(c[u]&&e[u]==m)
		{
			int uu=u; vector<int> ans;
			while(uu!=1) ans.eb(h[uu]),uu=g[uu];
			while(!ans.empty()) cout<<ans.back(),ans.pop_back();
			cout<<'\n'; return;
		}
		int i=a[u],j=b[u],k=c[u],l=d[u];
		rep(x,0,1)
		{
			int to=F(db[i][x],j+dx[i][x],k|(db[i][x]==n),l+dy[i][x]+(j+dx[i][x]));
			if(f[to]>f[u]+1) f[to]=f[u]+1,g[to]=u,h[to]=x,q[++tl]=to;
		}
	}
	cout<<"Impossible\n"; return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int T; cin>>T>>T;
	while(T--) Solve();
	return 0;
}