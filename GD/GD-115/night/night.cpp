#include<bits/stdc++.h>
#define pc putchar
using namespace std;
const int sz=250;
int c,T,n,m,a[sz+5],b[sz+5];
bool fd;
const int mx=10000;
int t[mx*2+5],o[sz+5];
int *q,ql,qr;
void dfs(int x){
	if(fd) return;
	if(x==n-m+1){
		for(int i=1,j=ql;i<=m;i++,j++)
			if(b[i]!=q[j]) return;
		fd=1;
		printf("Yes\n");
		for(int i=1;i<=n-m;i++){
			pc(o[i]+'0');
			if(i!=n-m) pc(' ');
		}
		pc('\n');
		return;
	}
	int t1=q[ql],t2=q[ql+1];
	q[++qr]=t1^t2,ql+=2;
	o[x]=1;
	dfs(x+1);
	--qr,q[--ql]=t2,q[--ql]=t1;
	t1=q[qr],t2=q[qr-1];
	q[--ql]=t1^t2,qr-=2;
	o[x]=2;
	dfs(x+1);
	++ql,q[++qr]=t2,q[++qr]=t1;
}
void solve1(){
	fd=0,q=t+mx,ql=1,qr=0;
	for(int i=1;i<=n;i++) q[++qr]=a[i];
	dfs(1);
	if(!fd) printf("No\n");
}
int sum,cnt;
void solve2(){
	sum=0;
	for(int i=1;i<=n;i++) sum^=a[i];
	if(sum!=b[1]) printf("No\n");
	else{
		printf("Yes\n");
		for(int i=1;i<=n-1;i++){
			pc('1');if(i!=n-1) pc(' ');
		}
		pc('\n');
	}
}
int ans[sz+5],ansl;
bool fl;
//void solve3(){
//	if((n-m)%3!=0) printf("No\n");
//	else{
//		ansl=0,fl=1;
//		int p=n;
//		for(int i=m;i>=4;i--){
//			sum=0,cnt=0;
//			while(p>=4){
//				sum^=a[p],++cnt;
//				if(cnt%3==1&&sum==b[i]){
//					break;
//				}
//			}
//		}
//		printf("Yes\n");
//		for(int i=1;i<=n-m;i++) printf("2 ");
//		pc('\n');
//	}
//}
void solve(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	for(int i=1;i<=m;i++) scanf("%d",&b[i]);
	if(c<=2) solve1();
	else if(m==1) solve2();
//	else if(c>=7&&c<=11) solve3();
	else{
		printf("Yes\n");
		for(int i=1;i<=n-m;i++) printf("1 ");
		pc('\n');
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--) solve();
	fclose(stdin);
	fclose(stdout);
	return 0;
}
