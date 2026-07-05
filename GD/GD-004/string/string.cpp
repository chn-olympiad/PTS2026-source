#include <bits/stdc++.h>
using namespace std;

#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define mkp make_pair
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define per(i,r,l) for(int i=r;i>=l;--i)

bool MemoryST;

const int N = 510;
const int M = 60;

struct node {
	int i, j, k, ty;
	node(int ii=0,int jj=0,int kk=0, int tyy=0) {
		i=ii;j=jj;k=kk; ty=tyy;
	}
};

string ss, s;
int B;
bool VS[N][M][N][2];
int n, k, f[N][M][N][2], vs[N][M][N][2];
int nxt[N], ad[N][2], to[N][2], sum[N];

//bitset<N> g[11][N][M][2]; //[N][M][2];

void init(int n) {
	rep(i,0,n) {
		rep(p,0,1) ad[i][p]=0;
		sum[i]=0;
	}
}

bool chk(int l, int r) {
	string t="";
	rep(i,l,r) t+=s[i];
	return (t<ss);
}

void init() {
	for(int i=2,j=0; i <= n; ++i) {
		while(j && s[j+1]!=s[i]) j=nxt[j];
		if(s[j+1]==s[i]) ++j; nxt[i]=j;
	}
	rep(i,1,n) rep(j,1,i) sum[i] += chk(j,i);
	rep(i,0,n) {
		string t="";
		rep(j,1,i) t+=s[j]; t+="0";
		int u=i;
		if(i==n) u=nxt[u];
		while(u && s[u+1]=='1') u=nxt[u];
		if(s[u+1]=='0')++u;
		rep(k,0,(int)t.size()-u-1) {
			string tt="";
			rep(l,k,(int)t.size()-1) tt+=t[l];
//			cout << tt << "\n";
			ad[i][0] += (tt<ss);
		}
		to[i][0]=u;
		t="";
		rep(j,1,i) t+=s[j]; t+="1";
		u=i;
		if (i==n) u=nxt[u];
		while(u && s[u+1]=='0') u=nxt[u];
		if(s[u+1]=='1')++u;
//		cout << u << " " << t.size() << "\n";
//		cout << t.size()-u-1 << "\n";
		rep(k,0,(int)t.size()-u-1) {
			string tt="";
			rep(l,k,(int)t.size()-1) tt+=t[l];
//			cout << tt << "\n";
			ad[i][1] += (tt<ss);
		}
		to[i][1] = u;
	}
}

void bfs() {
	queue<node>q;
	q.push(node(0,0,0, 0)); vs[0][0][0][0]=0;
	while(!q.empty()) {
		node u=q.front(); q.pop();
		int i=u.i, j=u.j, kk=u.k;
//		cout << i << " " << j << " " << k << " " << u.ty << " " << f[i][j][k][u.ty] << "\n";
		rep(p,0,1) {
			int nj=to[j][p];
			int nk=kk+ad[j][p];
			int ni=i+nk+sum[nj];
			int nt=((nj==n)|u.ty);
			if(ni <= k && nk <= B && vs[ni][nj][nk][nt]==-1) {
				f[ni][nj][nk][nt]=f[i][j][kk][u.ty]+1;
				q.push(node(ni,nj,nk,nt));
				vs[ni][nj][nk][nt]=j;
				VS[ni][nj][nk][nt]=u.ty;
			}
		}
	}
}

//int sol(int x) {
//	rep(j,0,n) {
//		rep(kk,0,k) {
//			rep(t,0,1)
//				g[x][j][kk][t].reset();
//		}
//	}
//	rep(j,0,n) {
//		rep(kk,0,k) {
//			rep(t,0,1) {
//				rep(p,0,1) {
//					int nj=to[j][p];
//					int nk=kk+ad[j][p];
//					int nt=(t|(nj==n));
//					g[x][nj][nk][nt] |= (g[x-1][j][kk][t]<<(nk+sum[nj]));
//				}
//			}
//		}
//	}
//	int ans=0x3f3f3f3f;
//	rep(i,0,k) {
//		rep(j,0,n) {
//			rep(kk,0,B) {
//				rep(t,0,1) {
//					if(vs[i][j][kk][t] >= 0 && g[x][j][kk][t][k-i])
//						ans=min(ans,x + f[i][j][kk][t]);
//				}
//			}
//		}
//	}
//	return ans;
//}

void Mainsolve() {
	cin>>n>>k>>s; init(n);
	ss=s; s = " " + s;
	init();
//	rep(i,0,n) {
//		cout<<nxt[i]<<" "<<ad[i][0]<<" " << ad[i][1] << " " << to[i][0] << " " << to[i][1] << " " << sum[i] << "\n";
//	}
//	exit(0);
	memset(f,0x3f,sizeof(f));
	memset(vs,-1,sizeof(vs));
	f[0][0][0][0]=0;
	rep(j,0,n)
		rep(kk,B,k)
			rep(t,0,1) rep(p,0,1) 
	B=k;
	bfs();
	int ans=0x3f3f3f3f;
//	rep(i,1,10) ans=min(ans,sol(i));
	rep(i,0,n)
		rep(j,0,k)
			ans=min(ans,f[k][i][j][1]);
	int x=k,y,z,u=1;
	if (ans==0x3f3f3f3f) cout<<"Impossible\n";
	else {
//		cout<<ans<<"\n";
		rep(i,0,n)
			rep(j,0,k)
				if(f[k][i][j][1]==ans) y=i,z=j;
		string as="";
		while(x) {
			int j=vs[x][y][z][u];
			int uu=u;
			u=VS[x][y][z][u];
			rep(p,0,1) if(to[j][p] == y && z >= ad[j][p] && x >= sum[y] + z){
				int nx=x-sum[y]-z;
				int nz=z-ad[j][p];
				if(f[nx][j][nz][u] + 1 == f[x][y][z][uu]) {
					if(p==0) as+="0"; else as+="1";
					x -= sum[y] + z; z -= ad[j][p]; y=j;
					break ;
				}
			}
		}
		int ppp=(int)as.size();
		rep(i,0,(ppp-1)/2) swap(as[i],as[ppp-1-i]);
		cout<<as<<"\n";
	}
}

bool MemoryED;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	
	cerr << fixed << setprecision(6) << (&MemoryST-&MemoryED)/1024.0/1024.0 << "\n";
	
	int c,T=1;cin>>c>>T;
	while(T--) Mainsolve();
	
	cerr << "\n" << 1e3*clock() / CLOCKS_PER_SEC << "ms\n"; 
}
