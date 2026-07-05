#include<cstdio>
using namespace std;
const int N=768;
int tc,t,n,m,a[N],b[N],tmp[N],ans[N],l,r,n2;
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&tc,&t);
	while(t--) {
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(m==1) {
			int ans=0;
			for(int i=1;i<=n;i++) ans^=a[i];
			if(ans==b[1]) {
				printf("Yes\n");
				for(int i=1;i<n;i++) printf("1 ");
				printf("\n");
			}
			continue;
		}
		n2=1<<(n-m);
		int fll=1;
		for(int i=0;i<n2;i++) {
			for(int j=1;j<=n;j++) tmp[j+n]=a[j];
			l=n+1;
			r=n+n;
			for(int j=0;j<n-m;j++) {
				if(i>>j&1) {
					tmp[l-1]=tmp[r]^tmp[r-1];
					--l;
					r-=2;
				} else {
					tmp[r+1]=tmp[l]^tmp[l+1];
					++r;
					l+=2;
				}
			} 
			int fl=1;
			for(int j=l;j<=r;j++) {
				if(tmp[j]!=b[j-l+1]) {
					fl=0;
					break;
				}
			}
			if(fl) {
				fll=0;
				printf("Yes\n");
				for(int j=0;j<n-m;j++) printf("%d ",((i>>j)&1)+1);
				printf("\n");
				break;
			}
		}
		if(fll) printf("No\n");
	}
	return 0;
}
//”Œº«£∫https://www.luogu.com.cn/article/1f0mcsi5
 
