#include<bits/stdc++.h>
namespace Sol{
	int X,t,n,m,i,j,x,y,a[303],b[303],C[1010],*c=C+303;
	void M(){
		if(scanf("%d%d",&X,&t),X^3)for(;t--;i=0){
			for(scanf("%d%d",&n,&m);i^n;scanf("%d",++i+a));
			for(i=0;i^m;scanf("%d",++i+b));
			for(i=1<<n-m;i--;){
				for(j=n-m,x=1,y=n,memcpy(c+1,a+1,n<<2);j;i&1<<--j?c[--x]=c[y-1]^c[y],y-=2:(c[++y]=c[x]^c[x+1],x+=2));
				for(j=x;j<=y;++j)if(c[j]^b[j-x+1])goto _;puts("Yes");for(j=n-m;j;printf("%c ","12"[i>>--j&1]));goto e;_:;
			}
			printf("No");e:putchar(10);
		}else for(;t--;y=0){
			for(scanf("%d%*d",&n),i=n;~i;--i,y^=x)scanf("%d",&x);
			if(y)puts("No");
			else{for(puts("Yes");--n;printf("1 "));putchar(10);}
		}
	}
}
int main(){return freopen("night.in","r",stdin),freopen("night.out","w",stdout),Sol::M(),0;}
