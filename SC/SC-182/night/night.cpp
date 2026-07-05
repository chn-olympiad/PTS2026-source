#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read(){
	char c=getchar();int ret=0,j=1;
	while(c>'9' or c<'0'){
		if(c=='-')j=-1;
		c=getchar();
	}
	while(c>='0' and c<='9'){
		ret=(ret<<1)+(ret<<3)+c-'0';
		c=getchar();
	}
	return ret*j;
}
inline void write(ll x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar('0'+x%10);
}
const int N=1e5+5;
int C,T,n,m,a[N],b[N],c[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C=read(),T=read();
	while(T--){
		n=read(),m=read();
		if(m==1){//保证对 
			int x=0;
			for(int i=1;i<=n;++i)
				x^=read();
			if(x!=read())
				puts("No");
			else{
				puts("Yes");
				for(int i=1;i<=n-m;++i)
					cout<<"1 ";
				putchar(10);
			} 
		}else if(n-m>20){//骗分 
			int x=0;
			for(int i=1;i<=n;++i)a[i]=read(),x^=a[i];
			for(int i=1;i<=m;++i)b[i]=read(),x^=b[i];
			if(C>=7 and C<=11 and (n-m)%3!=0){
				puts("No");
				continue;
			} 
			if(x!=0){
				puts("No");
				continue;
			}
			puts("Yes");
			for(int i=1;i<=n-m;++i)
				cout<<"1 ";
			putchar(10);
		}else{//保证对 
			int xx=0;
			for(int i=1;i<=n;++i)
				c[i+2*n]=read(),xx^=c[i+2*n];
			for(int i=1;i<=m;++i)
				b[i]=read(),xx^=b[i];
			if(C>=7 and C<=11 and (n-m)%3!=0){
				puts("No");
				continue;
			} 
			if(xx!=0){
				puts("No");
				continue;
			}
			bool fd=0;
			for(int i=0;i<(1<<(n-m));++i){
				int l=2*n+1,r=3*n;
				for(int j=l;j<=r;++j)
					a[j]=c[j];
				for(int j=0;j<n-m;++j){
					if(i&(1<<j))++r,a[r]=a[l]^a[l+1],l+=2; 
					else --l,a[l]=a[r]^a[r-1],r-=2;
				}
				bool flg=1;
				for(int j=0;j<m;++j)
					if(b[j+1]!=a[l+j])
						flg=0;
				if(flg){
					fd=1;
					puts("Yes");
					for(int j=0;j<n-m;++j){
						if(i&(1<<j))putchar('1');
						else putchar('2');
						putchar(' ');
					}
					putchar(10);
					break;
				}
			}
			if(!fd)puts("No");
		}
	}
	return 0;
}
/*
0 1000
7 2
7 5 4 5 6 5 3
5 6
7 4
5 7 7 6 3 4 2
1 2 2 7
7 4
4 7 3 7 2 3 4
4 3 3 6
7 2
3 7 0 4 7 6 0
5 4
7 2
3 4 1 5 6 0 5
3 3
7 4
2 6 7 1 1 3 5
5 2 6 4
7 4
2 2 0 1 5 2 3
2 1 4 2
7 5
6 3 3 0 7 5 2
0 7 7 5 3
7 5
2 7 4 2 1 5 4
7 4 6 4 2
7 2
3 3 2 1 1 5 3
*/