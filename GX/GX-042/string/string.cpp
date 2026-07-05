#include <bits/stdc++.h>
using namespace std;
const int N=2e2+10;
int C,T,n,k,m,cnt,ans;
char str[N];
int read(){
	int x=0;char c=getchar();
	while(c<'0'||c>'9') c=getchar();
	while(c>='0'&&c<='9') x=(x<<3)+(x<<1)+(c&15),c=getchar();
	return x;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	C=read(),T=read();
	if(C>=4&&C<=6){
		while(T--){
			n=read(),k=read(),ans=n*(n+1)/2-1;
			for(int i=1;i<=n;i++) str[i]=getchar();
			if(ans>k) puts("Impossible");
			else{
				for(int i=1;i<=n;i++) putchar('0');
				for(int i=1,j=(int)((k-ans)/(n-1))-((n>>1));i<=j;i++) putchar('0'),ans+=n-1;
				for(int i=0,cnt=N;i<=((n>>1));i++){
					int aans=ans+i*(n-1),tot=0;
					while(aans<k){
						tot++;
						for(int j=1;aans+j<=k;j++) aans+=j,tot++;
					}
					if((tot+i)<cnt) m=i,cnt=tot+i;
				} 
				for(int i=1;i<=m;i++) putchar('0'),ans+=n-1;
				while(ans<k){
					putchar('1');
					for(int i=1;ans+i<=k;i++) ans+=i,putchar('0');
				}
				putchar('\n');
			}
		}
	}
}
