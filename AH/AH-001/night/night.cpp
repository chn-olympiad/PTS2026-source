#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);++i)
#define rp(i,a,b) for(int i=(a);i>=(b);--i)
const int N=505;
int cid,T,a[N],n,m,b[N],ans[N],fll;
inline void dfs(int l,int r,int h) {
	if(r-l+1==n) {
		int fl=0;
		fr(i,1,n) if(a[l+i-1]!=b[i]) fl=1;
		if(!fl) {
			fll=1;
			printf("Yes\n");
			fr(i,1,h-1) printf("%d ",ans[i]);printf("\n");
		}
		return ;
	}
	if(fll) return ;
	int x=a[r+1];
	ans[h]=1;
	if(cid<7||cid>11||a[l]>1&&a[l+1]>1) {
		a[r+1]=a[l]^a[l+1];
		dfs(l+2,r+1,h+1);
		a[r+1]=x;
		if(fll) return ;
	}
	if(cid<7||cid>11||a[r]>1&&a[r-1]>1) {
		ans[h]=2;x=a[l-1];
		a[l-1]=a[r]^a[r-1];
		dfs(l-1,r-2,h+1);
		a[l-1]=x;
	}
	return ;
}
namespace sub1 {
	int f[N],s[N],dp[255][255][2],ss[N];
	inline void work() {
		f[1]=1;
		fr(i,1,m) if(f[i]) {
			fr(j,1,i) f[i-j+j*4]=j;
		}
		fr(i,1,m) s[i]=s[i-1]^a[i+100];
		memset(dp,0,sizeof(dp));
		fr(i,4,m) if(s[i]^s[3]==b[4]&&f[i-3]) dp[i][4][i==4]=i-3;
		fr(i,4,m) fr(j,4,n) fr(h,0,1) if(dp[i][j][h]) {
			fr(k,h?1:2,m-i) if(f[k]&&(s[i+k]^s[i])==b[j+1]) dp[i+k][j+1][h&(k==1)]=k;
		}
		if(!dp[m][n][0]&&!dp[m][n][1]) return printf("No\n"),void();
		printf("Yes\n");
		int x=m,y=n,h;
		if(dp[m][n][0]) h=0;else h=1;
		while(y>=4) {
			ss[y]=dp[x][y][h];
			x-=ss[y];--y;
			if(dp[x][y][1]) h=1;
			else h=0;
		}
		int cnt=0;
		rp(i,n,4) {
			int x=ss[i];
			if(x==1) break;
			while(x>4) {
				printf("2 2 1 ");
				x-=3;
			}
			++cnt;
			printf("2 2 ");
		}
		fr(i,1,cnt) printf("1 ");
		printf("\n");
		return ;
	}
}
namespace sub2 {
	int f[N][N][2],s[N];
	inline void work(int l,int r,int h) {
		if(l+r==1) return ;
		if(f[l][r][h]==1) printf("2 "),work(l+1,r-2,h);
		else printf("1 "),work(l-2,r+1,h);
	}
	inline void work() {
		f[1][0][0]=1;f[0][1][1]=1;
		fr(i,0,m) fr(j,0,m) fr(h,0,1) if(f[i][j][h]) {
			if(i>=1) f[i-1][j+2][h]=1;
			if(j>=1) f[i+2][j-1][h]=2;
		}
		fr(i,1,m) s[i]=s[i-1]^a[i+100];
		fr(l,1,m) fr(r,l,m) {
			if((s[r]^s[l-1])==b[2]) {
				if(f[l-1][m-r][0]&&f[0][r-l+1][1]) {
					printf("Yes\n");
					work(l-1,m-r,0);
					work(0,r-l+1,1);
					printf("\n");
					return ;
				}
				if(f[l-1][m-r][1]&&f[r-l+1][0][1]) {
					printf("Yes\n");
					work(l-1,m-r,1);
					work(r-l+1,0,1);
					printf("\n");
					return ;
				}
			}
			if((s[r]^s[l-1])==b[1]) {
				if(f[l-1][m-r][0]&&f[0][r-l+1][0]) {
					printf("Yes\n");
					work(l-1,m-r,0);
					work(0,r-l+1,0);
					printf("\n");
					return ;
				}
				if(f[l-1][m-r][1]&&f[r-l+1][0][0]) {
					printf("Yes\n");
					work(l-1,m-r,1);
					work(r-l+1,0,0);
					printf("\n");
					return ;
				}
			}
		}
		printf("No\n");
		return ;
	}
}
inline void work() {
	scanf("%d%d",&m,&n);
	fr(i,1,m) scanf("%d",&a[i+100]);
	fr(i,1,n) scanf("%d",b+i);
	if(n<1) return printf("No\n"),void();
	{
		int x=0,y=0;
		fr(i,1,m) x^=a[i+100];
		fr(i,1,n) y^=b[i];
		if(x!=y) return printf("No\n"),void();
	}
	if(cid>=7&&cid<=9) return sub1::work(),void();
	if(cid>=4&&cid<=6) return sub2::work(),void();
	fll=0;
	dfs(101,100+m,1);
	if(!fll) printf("No\n");
	return ;
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&cid,&T);
	while(T--) work();
	return 0;
}