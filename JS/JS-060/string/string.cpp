#include<bits/stdc++.h>
using namespace std;
const int N=207,M=2007;
namespace sub1{
	int n,k;
	char s[N],t[N];
	int cmp(int l,int r){
		int m=r-l+1;
		for (int i=1,p=l;i<=n && i<=m;++i,++p){
			if (s[i]>t[p]) return 1;
			if (s[i]<t[p]) return -1;
		}
		if (n>m) return 1;
		if (n<m) return -1;
		return 0;
	}
	void solve(){
		memset(s,0,sizeof s),memset(t,0,sizeof t);
		scanf("%d%d%s",&n,&k,s+1);
		for (int l=n;l<=15;++l)
			for (int ms=0;ms<(1<<l);++ms){
				for (int i=1;i<=l;++i)
					t[i]=((ms>>i-1)&1)^48;
				bool flag=0;
				int ct=0;
				for (int i=1;i<=l;++i)
					for (int j=i;j<=l;++j){
						int x=cmp(i,j);
						if (x==1) ++ct;
						if (!x) flag=1;
					}
				if (flag && ct==k){
					puts(t+1);
					return ;
				}
			}
		puts("Impossible");
	}
}
namespace sub2{
	char s[N],t[M],pre[M][N];
	int f[M][N];
	bool ans[M][N];
	void solve(){
		int n,k,all;
		scanf("%d%d%s",&n,&k,s+1),all=n*(n+1)/2-1;
		if (k<all){
			puts("Impossible");
			return ;
		}
		k-=all;
		memset(f,0x3f,sizeof f),memset(ans,0,sizeof ans);
		f[0][n-1]=0;
		for (int i=0;i<k;++i)
			for (int j=n-1;j;--j){
				if (f[i][j]+1<f[i][1]) f[i][1]=f[i][j]+1,ans[i][1]=1,pre[i][1]=j;
				if (i+j<=k && f[i][j]+1<f[i+j][min(j+1,n-1)])
					f[i+j][min(j+1,n-1)]=f[i][j]+1,ans[i+j][min(j+1,n-1)]=0,pre[i+j][min(j+1,n-1)]=j;
			}
		int x=k,y=1,ct=0;
		for (int i=1;i<n;++i)
			if (f[k][i]<f[k][y]) y=i;
		while (x){
			if (ans[x][y]) t[++ct]='1',y=pre[x][y];
			else t[++ct]='0',y=pre[x][y],x-=min(y+1,n-1);
		}
		puts(s+1);
		for (int i=ct;i;--i)
			putchar(t[i]);
		puts("");
	}
}
namespace sub3{
	void solve(){

	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int id,T;
	scanf("%d%d",&id,&T);
	while (T--){
		if (id<=3) sub1::solve();
		else if (id<=6) sub2::solve();
		else if (id<=9) sub3::solve();
	}
	return 0;
}