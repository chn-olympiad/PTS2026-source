#include<cstdio>
const int N=260;
int n,m;
int a[N],b[N],c[N*3];
int pre[N],sa,sb;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9')ch=='-'?f=0:0,ch=getchar();
	while(ch>='0'&&ch<='9')x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return f?x:-x;
}
inline void solvem1(){
	puts("Yes");
	for(int i=2;i<=n;++i)
		printf("1 ");
	putchar('\n');
}
inline int check(int l,int r){
	if((l%3==1&&r%3==0)||(l%3==0&&r%3==2))return 0;//left
	if((r%3==1&&l%3==0)||(r%3==0&&l%3==2))return 1;//right
	return -1;
}
inline void build(int l,int d,int r){
	while(l>3)printf("1 1 2 "),l-=3;
	while(r>3)printf("2 2 1 "),r-=3;
	if(l==2&&r==3)printf("1 2 2 1 "),l=0,r=1;
	else if(l==3&&r==2)printf("2 1 1 2 "),l=1,r=0;
	else if(l==1&&r==3)printf("2 1 2 "),l=1,r=0;
	else if(l==3&&r==1)printf("1 2 1 "),l=0,r=1;
	else if(l==2&&r==1)printf("1 2 "),l=1,r=0;
	else if(l==1&&r==2)printf("2 1 "),l=0,r=1;
	else if(l==2&&r==0)printf("1 "),l=0,r=1;
	else if(l==0&&r==2)printf("2 "),l=1,r=0;
	while(d>3)printf(l?"2 2 1 ":"1 1 2 "),d-=3;
	if(d==2)printf(l?"2 ":"1 ");
	putchar('\n');
}
inline void solvem2(){
	if(n==m){
		for(int i=1;i<=n;++i)if(a[i]!=b[i])
			return puts("No"),void();
		return puts("Yes\n"),void();
	}
	for(int i=1;i<=n;++i)
		pre[i]=pre[i-1]^a[i];
	for(int i=1,t1=-1,t2=-1;i<=n;++i)for(int j=i;j<=n;++j)if((t1=check(i-1,n-j))!=-1){
//			printf("%d %d %d\n",i,j,t1);
		if((pre[j]^pre[i-1])==b[1]){
			t2=(j-i+1)%3;
			if((!t1&&t2==2)||(t1&&t2==1))return puts("Yes"),build(i-1,j-i+1,n-j);
		}
		if((pre[j]^pre[i-1])==b[2]){
			t2=(j-i+1)%3;//printf("%d %d\n",t2,(!t1&&t2==2)||(t1&&t2==1));
			if((!t1&&t2==1)||(t1&&t2==2))return puts("Yes"),build(i-1,j-i+1,n-j);
		}
	}
	puts("No");
}
inline void solve(){
	n=read(),m=read(),sa=0,sb=0;
	for(int i=1;i<=n;++i)
		c[i+n]=a[i]=read(),sa^=a[i];
	for(int i=1;i<=m;++i)
		b[i]=read(),sb^=b[i];
	if(sa!=sb)return puts("No"),void();
	if(m==1)return solvem1();
	else if(m==2)return solvem2();
	int d=n-m,l=n+1,r=n+n;
	for(int s=0;s<1<<d;++s){
		l=n+1,r=n+n;
		for(int i=0;i<d;++i)
			if(s>>i&1)c[--l]=c[r]^c[r-1],r-=2;
			else c[++r]=c[l]^c[l+1],l+=2;
//		for(int i=l;i<=r;++i)
//			printf("%d%c",c[i]," \n"[i==n]);
		for(int i=l;i<=r;++i)if(c[i]!=b[i-l+1])
			goto Break;
		puts("Yes");
		for(int i=0;i<d;++i)printf("%d ",(s>>i&1)+1);
		return putchar('\n'),void();
		Break:{};
		for(int i=1;i<=n;++i)
			c[i+n]=a[i];
	}
	puts("No");
}
int main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	int c=read(),T=read();
	while(T--)solve();
	return 0;
}
/*
12:10 24 pts
*/
