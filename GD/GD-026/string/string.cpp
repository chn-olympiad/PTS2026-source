#include<bits/stdc++.h>
#define Mp make_pair
#define eb emplace_back
#define il inline
#define fi first
#define se second
#define gc getchar
#define pc putchar
#define mems(x,y) memset(x,y,sizeof x)
#define rep(i,x,y) for(int i=x;i<=y;i++)
#define drep(i,x,y) for(int i=x;i>=y;i--)
#define go(i,u) for(int i=head[u];i;i=e[i].nxt)
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N=207,M=3e3+7,inf=0x3f3f3f3f,mod=0;
const ll INF=1ll*inf*inf;
bool Mbe;
int n,m,mm,dp[M][N][117][2];
pair<int,int> frm[M][N][117][2];
int fail[N],f[N][2],g[N][2],h[N];
char s[N];
void ntym(){
	scanf("%d%d%s",&n,&m,s+1),mm=min(m,(int)(2*sqrt(m)));
	rep(i,2,n){
		int j=fail[i-1];
		while(j&&s[i]!=s[j+1]){
			j=fail[j];
		}
		if(s[i]==s[j+1]){
			j++;
		}
		fail[i]=j;
	}
	rep(i,0,n-1){
		rep(j,0,1){
			int p=i;
			while(p&&s[p+1]!='0'+j){
				p=fail[p];
			}
			if(s[p+1]=='0'+j){
				p++;
			}
			f[i][j]=p;
		}
	}
	f[n-1][s[n]-'0']=fail[n];
	//还要处理恰好匹配情况 
	rep(i,0,n-1){
		rep(j,0,1){
			int p=i;g[i][j]=0;
			while(p){
				if(s[p+1]>'0'+j){
					g[i][j]++;
				}
				p=fail[p];
			}
			if(s[1]>'0'+j){
				g[i][j]++;
			}
		}
	}
	rep(i,0,n-1){
		int j=i;h[i]=0;
		while(j){
			h[i]++,j=fail[j];
		}
	}
	mems(dp,0x3f);
	dp[0][0][0][0]=0;
	rep(i,0,m){
		drep(j,n-1,0){
			rep(k,0,mm){
				rep(op,0,1){
					if(dp[i][j][k][op]>1e8){
						continue;
					}
					rep(l,0,1){
						int nj=f[j][l],nk=k+g[j][l],ni=i+nk+h[nj],nop=op||(j==n-1&&l+'0'==s[n]);
						if(ni>m){
							continue;
						}
						int &v=dp[ni][nj][nk][nop];
						v=min(v,dp[i][j][k][op]+1);
						if(v==dp[i][j][k][op]+1){
							frm[ni][nj][nk][nop]=Mp(j,(l<<1)|op);
						}
					}
				}
			}
		}
	}
	int x=0,y=0;
	rep(i,0,n){
		rep(j,0,mm){
			if(dp[m][i][j][1]<dp[m][x][y][1]){
				x=i,y=j;
			}
		}
	}
	if(dp[m][x][y][1]>1e8){
		puts("Impossible");
		return;
	}
	int i=m,j=x,k=y,op=1;
	vector<int> ans;
	while(i||j||k||op){
		int l=frm[i][j][k][op].se>>1,nop=frm[i][j][k][op].se&1,nj=frm[i][j][k][op].fi,nk=k-g[nj][l],ni=i-h[j]-k;
		ans.eb(l);
		i=ni,j=nj,k=nk,op=nop;
	}
	while(ans.size()){
		printf("%d",ans.back());
		ans.pop_back();
	}
	puts("");
}
bool Med;
signed main(){
	cerr<<(&Mbe-&Med)/1048576.0<<'\n';
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int yh,t=1;
	scanf("%d%d",&yh,&t);
	while(t--){
		ntym();
	}
}
/*
1666.87
0 1
4 20
1100
*/
