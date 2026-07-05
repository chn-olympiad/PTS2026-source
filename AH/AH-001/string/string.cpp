#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);++i)
#define rp(i,a,b) for(int i=(a);i>=(b);--i)
const int N=55,M=2005,inf=1e9;
int cid,T,n,m;char s[N];
namespace sub0 {
	int f[M][2],fm[M][2],cc[M];
	inline void work() {
		fr(i,0,m) f[i][0]=f[i][1]=inf;f[0][0]=0;
		fr(i,1,m) {
			cc[i]=0;
			fr(j,1,n-1) if(i>=j) cc[i]+=i-j+1;
		}
		fr(i,0,m) fr(h,0,1) if(f[i][h]<inf) fr(j,1,m) if(cc[j]+i<=m) {
			if(f[i+cc[j]][h|(n<=j)]>f[i][h]+j+1) {
				f[i+cc[j]][h|(n<=j)]=f[i][h]+j+1;
				fm[i+cc[j]][h|(n<=j)]=j;
			}
		}
		else break;
		if(f[m][1]==inf) return printf("Impossible\n"),void();
		int x=m,h=1;
		while(x) {
			int y=fm[x][h];
			fr(i,1,y) putchar('0');
			x-=cc[y];
			if(x) putchar('1');
			if(h) {
				if(f[x][1]+y+1==f[x+cc[y]][1]) h=1;
				else h=0;
			}
		}
		putchar('\n');
		return ;
	}
}
namespace sub1 {
	int len,a[N],ans[N],an;
	inline void ck() {
		int cnt=0,fl=0;
		fr(i,1,len) {
			int h=0;
			while(h<len-i+1&&h<n&&ans[i+h]==a[1+h]) ++h;
			if(h<n&&a[h+1]==1) cnt+=len-(i+h-1);
			cnt+=min(h,n-1);
			if(h==n) fl=1;
		}
		if(cnt==m&&fl) an=len;
		return ;
	}
	inline void dfs(int x) {
		if(x>len) return ck();
		if(an) return ;
		ans[x]=0;dfs(x+1);
		if(an) return ;
		ans[x]=1;dfs(x+1);
	}
	inline void work() {
		an=0;
		fr(i,1,n) a[i]=s[i]-'0';
		fr(i,1,15) {
			len=i,dfs(1);
			if(an) break;
		}
		if(an) {fr(i,1,an) putchar(ans[i]+'0');putchar('\n');}
		else printf("Impossible\n");
		return ;
	}
}
namespace sub2 {
	int f[2][N][N][2][M];bitset<205>fm[2][N][N][2][M];
	inline void work() {
		int cnt0=0,cnt1=0;
		fr(i,1,n) if(s[i]=='0') ++cnt0;else ++cnt1;
		memset(f,0,sizeof(f));
		f[0][0][0][0][0]=1;
		fr(i,0,200) {
			int d=i&1,t=d^1;
			fr(j,0,cnt0) fr(k,0,cnt1) fr(h,0,1) fr(l,0,m) f[t][j][k][h][l]=0;
			fr(j,0,cnt0) fr(k,0,cnt1) {
				if(f[d][j][k][1][m]) {
					rp(l,i,1) if(fm[d][j][k][1][m][l]) putchar('1');else putchar('0');putchar('\n');
					return ;
				}
				int c0=j+1,c1=k,z,ad=0;
				if(c0>cnt0) c0=cnt0,c1=0;
				if(c0==cnt0) z=c0+c1;
				else z=c0;
				if(z>=cnt0&&z<n) ad+=i+1-(c0+c1);
				ad+=min(n-1,z);
				fr(h,0,1) fr(l,0,m-ad) if(f[d][j][k][h][l]) {
					int h1=h|(z==n);
					if(!f[t][c0][c1][h1][l+ad]) {
						f[t][c0][c1][h1][l+ad]=1;
						fm[t][c0][c1][h1][l+ad]=fm[d][j][k][h][l];
						fm[t][c0][c1][h1][l+ad][i+1]=0;
					}
				}
				c0=0,c1=min(j?1:k+1,cnt1),ad=0;
				if(c0==cnt0) z=c0+c1;
				else z=c0;
				if(z>=cnt0&&z<n) ad+=i+1-(c0+c1);
				ad+=min(n-1,z);
				fr(h,0,1) fr(l,0,m-ad) if(f[d][j][k][h][l]) {
					int h1=h|(z==n);
					if(!f[t][c0][c1][h1][l+ad]) {
						f[t][c0][c1][h1][l+ad]=1;
						fm[t][c0][c1][h1][l+ad]=fm[d][j][k][h][l];
						fm[t][c0][c1][h1][l+ad][i+1]=1;
					}
				}
			}
		}
		printf("Impossible\n");
		return ;
	}
}
inline void work() {
	scanf("%d%d%s",&n,&m,s+1);
	int fl=0;
	fr(i,1,n) if(s[i]!='0') fl=1;
	if(!fl) return sub0::work(),void();
	if(cid<=3) return sub1::work(),void();
	return sub2::work(),void();
	return ;
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&cid,&T);
	while(T--) work();
	return 0;
}