#include<cstdio>
#include<cstring>
using namespace std;
const int N=505;
char s[N];
int n,k,tc,t;
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	return 0;
	scanf("%d%d",&tc,&t);
	while(t--) {
		scanf("%d%d",&n,&k);
		scanf("%s",s);
		int fll=1;
		for(int i=n;i<=15;i++) {
			for(int j=0;j<(1<<i);j++) {
				int fl=0,cnt=0;
				for(int l=0;l<=i-n;l++) {
					int f=1;
					for(int m=0;m<n;m++) {
						if(s[m]-'0'!=((j>>l+m)&1)) {
							fl=0;
							break;
						}
					}
					if(f) {
						fl=1;
						break;
					}
				}
				for(int l=0;l<i;l++) {
					for(int m=l;m<i;m++) {
						int f=0;
						for(int p=l;p<=m;p++) {
							if(p-l>=n) break;
							int xx=s[p-l]-'0',yy=(j>>p)&1;
							if(xx<yy) break;
							else if(xx>yy) {
								f=1;
								break;
							}
							if(p==m&&m-l<n) {
								fl=1;
								break;
							}
						}
						cnt+=f;
					}
				}
				if(cnt!=k) continue;
				fll=0;
				for(int l=0;l<i;l++) {
					putchar((j&1)+'0');
					j>>=1;
				}
				putchar('\n');
				break;
			}
			if(!fll) break;
		}
		if(fll) printf("Impossible\n");
	}
	return 0;
}
//”Œº«£∫https://www.luogu.com.cn/article/1f0mcsi5
 
