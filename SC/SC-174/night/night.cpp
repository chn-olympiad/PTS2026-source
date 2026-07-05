#include<bits/stdc++.h>
using namespace std;
const int maxn=250+10;
int tid,T,n,m,ans=0,a[maxn],b[maxn],c[maxn],d[maxn],e[maxn][maxn],f[maxn],pans[maxn];
void change(int ok,int len){
	int plen=len-1;
	if(!ok){
		for(int i=1;i<plen;i++) d[i]=c[i+2];
		d[plen]=(c[1]^c[2]);
	} else {
		for(int i=2;i<=plen;i++) d[i]=c[i-1];
		d[1]=(c[len-1]^c[len]);
	}
	for(int i=1;i<=plen;i++) c[i]=d[i];
	return ;
}
void dfs(int x,int len){
	if(ans) return ;
	if(x>n-m){
		int ok=1;
		for(int i=1;i<=len;i++){
			if(b[i]!=c[i]){
				ok=0;
				break;
			}
		}
		if(ok){
			ans=1;
			for(int i=1;i<=n-m;i++) pans[i]=f[i];
		}
		return ;
	}
	for(int i=1;i<=len;i++) e[x][i]=c[i];
	f[x]=1; change(0,len); dfs(x+1,len-1);
	for(int i=1;i<=len;i++) c[i]=e[x][i];
	f[x]=2; change(1,len); dfs(x+1,len-1);
	for(int i=1;i<=len;i++) c[i]=e[x][i];
	return ;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>tid>>T;
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(m==1){
			int t=0;
			for(int i=1;i<=n;i++) t^=a[i];
			if(t==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("1 ");
				printf("\n");
			} else printf("No\n");
		} else if(n-m<=16){
			for(int i=1;i<=n;i++) c[i]=a[i];
			ans=0; dfs(1,n);
			if(ans){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("%d ",pans[i]);
				printf("\n");
			} else printf("No\n");
		} else printf("No\n");
	}
	return 0;
}