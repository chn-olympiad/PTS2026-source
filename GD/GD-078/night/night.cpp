#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
#define int long long
using namespace std;
int read(){
	char c=getchar();int res=0,fg=1;
	while(c<'0'&&c>'9'){if(c=='-')fg=-1;c=getchar();}
	while(c>='0'&&c<='9')res=(res<<3)+(res<<1)+(c-'0'),c=getchar();
	return res*fg;
}
void write(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar('0'+x%10);
}
int gch(){
	char c=getchar();
	while(c!='0'&&c!='1')c=getchar();
	return c=='1';
}
const int maxn=5005;
const int mod=998244353;
int n,m,k,q;
int a[maxn],b[maxn],cnt,sttt1[maxn];
void dfs1(int cur,int l,int r){
	if(cnt)return;
	if(!cur){
		bool fg=1;
		for(int i=1;i<=m;i++)if(a[i+l-1]!=b[i])fg=0;
		if(fg){
			puts("Yes");
			for(int i=n-m;i;i--)write(sttt1[i]),putchar(' ');putchar('\n');
			cnt++;
		}
		return;
	}
	int p=a[l],q=a[l+1],rr=a[r],s=a[r-1];
	a[r+1]=p^q;sttt1[cur]=1;
	dfs1(cur-1,l+2,r+1);
	a[l]=p,a[l+1]=q,a[r]=rr,a[r-1]=s;
	a[l-1]=rr^s;sttt1[cur]=2;
	dfs1(cur-1,l-1,r-2);
	a[l]=p,a[l+1]=q,a[r]=rr,a[r-1]=s;
}
void solve1(){
	n=read(),m=read();cnt=0;
	for(int i=1;i<=n;i++)a[i+n]=read();
	for(int j=1;j<=m;j++)b[j]=read();
	dfs1(n-m,n+1,n+n);
	if(!cnt)puts("No");
}
void solve2(){
	n=read(),m=read();cnt=0;
	for(int i=1;i<=n;i++)a[i]=read(),cnt^=a[i];
	if(cnt==read()){
		puts("Yes");
		for(int i=1;i<n;i++)printf("1 ");putchar('\n');
	}else{
		puts("No");
	}
}
int tag[maxn];
void solve3(){
	n=read(),m=read();
	int qwqa=0,qwqb=0;
	for(int i=1;i<=n;i++)a[i]=read(),qwqa^=a[i];
	for(int i=1;i<=m;i++)b[i]=read(),qwqb^=b[i];
	if(qwqa!=qwqb){puts("No");return;}
	bool meq3=0;
	if(m==3){
		meq3=1;puts("Yes");
		for(;n>=6;n-=3)printf("2 2 1 ");
		if(n==5)printf("2 1");
		if(n==4)printf("2 ");putchar('\n');
		return;
	}
	int ta=0,tb=0;
	int i=4,j=3,lst=3;
	for(bool fg=0;i<=m;i++){
		lst=j;
		tb^=b[i];
		ta^=a[++j];
		if(fg==1)ta^=a[++j];
		while((j%3!=i%3||ta!=tb)&&j<=n)ta^=a[++j],fg=1;
		if(j>n){puts("No");return;}
		tag[i]=j-lst;
	}
	for(j++;j<=n;j++)ta^=a[j];tag[m]=n-lst;
	if(tag[m]%3!=1){puts("No");return;}
	if(ta==tb)puts("Yes");
	else {puts("No");return;}
	for(int i=m;i>3;i--){
		if(tag[i]>4)for(;tag[i]>4;tag[i]-=3)printf("2 2 1 ");
		if(tag[i]>1)printf("2 2 ");
		else cnt++;
	}
	for(int i=m;i>3+cnt;i--)printf("1 ");putchar('\n');
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C=read(),T=read();
	while(T--){
//		cerr<<T<<' ';
		if(C<=2)solve1();
		else if(C==3)solve2();
		else if(C>=7&&C<=11)solve3();
//		cerr<<endl;
	}
	return 0;
}
/*
1 1 1 370107164 8211590 139154134 929773138 213328916 463604378 1041168188 308031870 910292348 992619738 15261862 992660876 793969758 601730772 693652150 140733102 435434322 709172704 474619738 934228988 367388026 1026171606 822821490 1061862254 43517800 211986942 113530766 10596758 723651612 583725916 173351250 9550736 792438324 1066921632 138130654 883477350 168103186 691359542 933657196 206287606 658743828 833288908 879919542 439335932 535856368 76562020 822003506
1 1 1 376582042 1059087492 908865898 345057652 176546914 664296262 934228988 432309726 473432060 120967082 934042238 540996398 446884398 96684012

*/
