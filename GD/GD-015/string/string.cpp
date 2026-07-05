#include <bits/stdc++.h>
#define fo(i,l,r) for(int i(l); i<=(r); ++i)
#define fu(i,l,r) for(int i(l); i<(r); ++i)
#define fd(i,l,r) for(int i(l); i>=(r); --i)
#define eb emplace_back
#define pb push_back
#define fi first
#define se second
using namespace std;
const int N=205,M=105,K=3005,S=N*M*K*2;
int n,k,p[N],a[N],c[N][2],cnt[N],ceq[N];
vector<int> e[N];
char s[N];
struct Node {
	int p,d;
} f[N][M][K][2];
inline int enc(int x,int y,int z,int t) {
	if(z>k) return -1;
	return t|z<<1|y<<14|x<<21;
}
inline void dec(int u,int &x,int &y,int &z,int &t) {
	x=u>>21,y=u>>14&127,z=u>>1&8191,t=u&1;
}
int bfs() {
	memset(f,-1,sizeof(f));
	static int que[S];
	int *l=que,*r=que;
	*r++=0;
	f[0][0][0][0].d=0;
	for(; l!=r; ++l) {
		int u=*l,x,y,z,t;
		dec(u,x,y,z,t);
		int d=f[x][y][z][t].d;
		fo(i,0,1) {
			int xx=c[x][i];
			if(xx==n) xx=p[n];
			int yy=y+(i==0?cnt[x]:0),zz=z+y+(i==0?ceq[x]:cnt[x])-(c[x][i]==n),tt=t||c[x][i]==n;
			int v=enc(xx,yy,zz,tt);
			if(v!=-1&&f[xx][yy][zz][tt].d==-1)f[xx][yy][zz][tt].d=d+1,f[xx][yy][zz][tt].p=u<<1|i,*r++=v;
		}
		if(t&&z==k) return u;
	}
	return -1;
}
string ans;
void dfs(int u) {
	if(!u) return ;
	int x,y,z,t;
	dec(u,x,y,z,t);
	dfs(f[x][y][z][t].p>>1);
	ans+="01"[f[x][y][z][t].p&1];
}
void solve() {
	cin>>n>>k>>s+1;
	p[1]=0;
	fo(i,2,n) {
		int k=p[i-1];
		while(k&&s[k+1]!=s[i]) k=p[k];
		if(s[k+1]==s[i]) ++k;
		p[i]=k;
	}
	fo(i,1,n) a[i]=s[i]-'0';
	a[n+1]=-1;
	cnt[0]=a[1]==1;
	fo(i,1,n) cnt[i]=cnt[p[i]]+(a[i+1]==1);
	ceq[0]=1;
	fo(i,1,n) ceq[i]=ceq[p[i]]+1;
	fo(i,0,n)
		fo(j,0,1) {
			int u=i;
			while(u&&a[u+1]!=j) u=p[u];
			c[i][j]=u+(a[u+1]==j);
		}
	int u=bfs();
	if(u==-1) {
		cout<<"Impossible\n";
		return ;
	}
	ans="";
	dfs(u);
	cout<<ans<<'\n';
}
void clear() {

}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int tid,Ts;
	cin>>tid>>Ts;
	while(Ts--) solve(),clear();
	return 0;
}