#include<bits/stdc++.h>
using namespace std;

#define Fre(a) freopen(a".in","r",stdin);freopen(a".out","w",stdout);

const int N=1010;

int c,t;
int n,m;
int a[N],b[N];
int ans[N];
int f[N][N],g[N][N];

bool dfs(int l,int r,int stp=1){
//	printf("%d %d:",l,r);
//	for(int i=l;i<=r;++i) printf("%d ",a[i]);puts("");
	if(r-l+1==m){
		for(int i=l,j=1;i<=r;++i,++j)
			if(a[i]!=b[j])
				return 0;
		puts("Yes");
		for(int i=1;i<stp;++i) printf("%d ",ans[i]);
		puts("");
		return 1;
	}
	ans[stp]=1;
	int t=a[r+1];
	a[r+1]=a[l]^a[l+1];
	if(dfs(l+2,r+1,stp+1)) return a[r+1]=t,1;
	a[r+1]=t;
	ans[stp]=2;
	t=a[l-1];
	a[l-1]=a[r]^a[r-1];
	if(dfs(l-1,r-2,stp+1)) return a[l-1]=t,1;
	a[l-1]=t;
	return 0;
}
int main(){
	Fre("night");
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		for(int i=n+1;i<=n*2;++i) scanf("%d",a+i);
		for(int j=1;j<=m;++j) scanf("%d",b+j);
		if(n<=16&&m<=16){if(!dfs(n+1,n*2)) puts("No");}
		else{
//			puts("saaskjasdf");
			f[n+3][3]=1;
			for(int i=n+4;i<=n+n;++i)
				for(int j=4;j<=m;++j){
					int k=1;
					while(i-k>=n+3){
						int x=0;
						for(int l=i-k+1;l<=i;++l) x^=a[l];
//						printf("%d %d %d %d\n",i,k,x,j);
						if(x==b[j]&&f[i-k][j-1]) f[i][j]=1,g[i][j]=k;
						k*=4;
					}
				}
			if(f[n+n][m]){
				int p=n+n;
				puts("Yes");
				for(int j=m;j;--j){
					int k=g[p][j];
					while(k>1){
						for(int i=1;i<=k/2;++i) printf("2 ");
						for(int i=1;i<=k/4;++i) printf("1 ");
						k/=4;
					}
					p-=g[p][j];
				} 
			}
			else puts("No");
		}
	}
	
	return 0;
}