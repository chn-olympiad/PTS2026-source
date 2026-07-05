#include <cstdio>
const int N=255;
int n,m,a[N],b[N],c[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int i,j,t,s1,s2,hh,tt;
	for(scanf("%*d%d",&t);t>0;t--){
		scanf("%d%d",&n,&m),s1=s2=0;
		for(i=0;i<n;i++) scanf("%d",&a[i]),s1^=a[i];
		for(i=0;i<m;i++) scanf("%d",&b[i]),s2^=b[i];
		if(s1!=s2){ puts("No"); continue; }
		if(m==1){
			puts("Yes");
			for(i=1;i<=n-m;i++) putchar('1'),putchar(' ');
			putchar('\n'); continue;
		}
		for(i=0;i<(1<<n-m);i++){
			for(j=0;j<n;j++) c[j+n]=a[j];
			hh=n,tt=n*2-1;
			for(j=0;j<n-m;j++)
				if(i>>j&1) c[hh-1]=c[tt]^c[tt-1],hh--,tt-=2;
				else c[tt+1]=c[hh]^c[hh+1],tt++,hh+=2;
			for(j=0;j<m;j++) if(c[hh+j]!=b[j]) break;
			if(j==m) break;
		}
		if(i==(1<<n-m)){ puts("No"); continue; }else puts("Yes");
		for(j=0;j<n-m;j++) putchar((i>>j&1)+'1'),putchar(' ');
		putchar('\n');
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}