#include<bits/stdc++.h>
using namespace std;
#define int long long
const int cL=(1<<15)+10;
int cLen=1<<15;
char obuf[cL],buf[cL],*O=obuf,*p1=buf,*p2=buf;
#define gc getchar()
#define pc(x) putchar(x)
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,cL,stdin),p1==p2)?EOF:*p1++)
#define flush() (fwrite(obuf,1,O-obuf,stdout),O=obuf)
#define putchar(x) (O-obuf==cLen&&(flush(),0)?:*O++=x)
#define rd read()
int read(int u=0,char c=getchar(),bool f=false){
	for(;!isdigit(c);c=getchar()) f|=c=='-';
	for(;isdigit(c);c=getchar()) u=(u<<1)+(u<<3)+(c^'0');
	return f?-u:u;
}void wt(int x){
	if(x<0) pc('-'),x=-x;
	if(x>9) wt(x/10);
	pc((x%10)^'0');
}void wt(int x,char c){wt(x),putchar(c);}
const int N=300;
int n,m,a[N],b[N],c[3*N],head=1,tail;
void work(){
	n=rd;m=rd;int sum1=0,sum2=0;
	for(int i=1;i<=n;i++) a[i]=rd,sum1^=a[i];
	for(int i=1;i<=m;i++) b[i]=rd,sum2^=b[i];
	if(sum1==sum2){pc('Y');pc('e');pc('s');pc('\n');for(int i=1;i<=n-m;i++) wt(1," \n"[i==n-m]);}
	else{pc('N');pc('o');pc('\n');}
}void solve(){
	n=rd,m=rd;
	for(int i=1;i<=n;i++) a[i]=c[i]=rd;
	for(int i=1;i<=m;i++) b[i]=rd;
	if(n==m){bool flag=1;
		for(int i=1;i<=n;i++) if(a[i]!=b[i]) flag=0;
		if(flag) {pc('Y');pc('e');pc('s');pc('\n');pc('\n');}
		else {pc('N');pc('o');pc('\n');}
		return ;
	}
	for(int i=0;i<(1<<n-m);i++){
		for(int j=1;j<=n;j++) c[n+j]=a[j];head=n+1,tail=2*n;
		for(int j=1;j<=n-m;j++)
			if(i>>j-1&1) c[--head]=c[tail]^c[tail-1],tail-=2;
			else c[++tail]=c[head]^c[head+1],head+=2;
		bool flag=1;for(int j=head;j<=tail;j++) if(c[j]!=b[j-head+1]) flag=0;
		if(flag){pc('Y');pc('e');pc('s');pc('\n');for(int j=1;j<=n-m;j++) pc(((i>>j-1&1)+1)^'0'),pc(' ');pc('\n');return ;}
	}pc('N');pc('o');pc('\n');
}
main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=rd,T=rd;
	if(12<=c&&c<=16) while(T--) work();
	else while(T--) solve();
	return flush(),0;
}/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
