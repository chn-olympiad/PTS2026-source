#include<bits/stdc++.h>
typedef long long ll;
inline void rd(){}
template<typename T,typename ...U>
inline void rd(T &x,U &...args){
	T f=1;x=0;int ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')x=x*10+(ch-48),ch=getchar();
	x*=f;rd(args...);
}
const int N=257;
int c,T,n,m;
int a[N],b[N];
namespace Sub1{
	int c[N];
	inline void Solve(){
		int fg=0;
		for(int t=0;t<(1<<(n-m));t++){
			for(int i=n+1;i<=2*n;i++)c[i]=a[i-n];
			int L=n+1,R=2*n;
			for(int i=0;i<n-m;i++){
				if(t>>i&1){
					c[L-1]=c[R]^c[R-1];
					R-=2,L-=1;
				}else{
					c[R+1]=c[L]^c[L+1];
					L+=2,R+=1;
				}
			}
			int flag=1;
			for(int i=L;i<=R;i++)flag&=(c[i]==b[i-L+1]);
			if(flag){
				fg=1;
				puts("Yes");
				for(int i=0;i<(n-m);i++){
					printf("%d ",(t>>i&1)+1);
				}printf("\n");
				break;
			}
		}
		if(!fg){
			puts("No");
		}
	}
}
namespace Sub2{
	inline void Solve(){
		int now=0;
		for(int i=1;i<=n;i++)now^=a[i];
		if(now==b[1]){
			puts("Yes");
			for(int i=1;i<=n-m;i++)printf("1 ");
			printf("\n");
		}else{
			puts("No");
		}
	}
}
namespace Sub3{
	inline void Solve(){
		int A=b[1],B=b[2],now=0,all=0;
		for(int i=1;i<=n;i++)all=all^a[i];
		if((A^B)!=all){
			puts("No");
			return ;
		}
		if(n%3==2){
			for(int i=1;i<=n;i++){
				now=now^a[i];
				if((i%3==1)&&now==A){
					puts("Yes");
					for(int j=1;j<=i/3;j++)printf("1 1 2 ");
					for(int j=1;j<=(n-i)/3;j++)printf("2 2 1 ");
					printf("\n");
					return ;
				}
			}
		}
		if(n%3==0){
			for(int i=1;i<=n;i++){
				now=now^a[i];
				if(now!=B)continue;
				if(i%3==2){
					puts("Yes");
					for(int j=1;j<=i/3;j++)printf("1 1 2 ");
					for(int j=1;j<=(n-i)/3;j++)printf("2 2 1 ");
					printf("1 \n");
					return ;
				}
				if(i%3==1){
					puts("Yes");
					for(int j=1;j<=i/3;j++)printf("1 1 2 ");
					for(int j=1;j<=(n-i)/3;j++)printf("2 2 1 ");
					printf("2 \n");
					return ;
				}
			}
		}
		for(int l=2;l<n;l++){
			int now=0;
			for(int r=l;r<n;r++){
				now^=a[r];
				if((r-l+1)%3==1&&now==A&&l%3==(n-r)%3){
					puts("Yes");
					for(int j=3;j<l-1;j+=3)printf("1 1 2 ");
					for(int j=3;j<n-r;j+=3)printf("2 2 1 ");
					if(l%3==0){
						printf("1 2 2 1 ");
					}else if(l%3==1){
						printf("1 2 1 ");
					}else{
						printf("2 1 ");
					}
					for(int j=1;j<=(r-l+1)/3;j++)printf("1 1 2 ");
					printf("\n");return ;
				}
			}
		}
		for(int l=2;l<n;l++){
			int now=0;
			for(int r=l;r<n;r++){
				now^=a[r];
				if((r-l+1)%3==1&&now==B&&(l-1)%3==(n-r+1)%3){
					puts("Yes");
					for(int j=3;j<l-1;j+=3)printf("1 1 2 ");
					for(int j=3;j<n-r;j+=3)printf("2 2 1 ");
					if(l%3==0){
						printf("1 2 ");
					}else if(l%3==1){
						printf("2 1 1 2 ");
					}else{
						printf("2 1 2 ");
					}
					for(int j=1;j<=(r-l+1)/3;j++)printf("2 2 1 ");
					printf("\n");return ;
				}
			}
		}
		puts("No");
	}
}
inline void Solve(){
	rd(n,m);
	for(int i=1;i<=n;i++)rd(a[i]);
	for(int i=1;i<=m;i++)rd(b[i]);
	if(c<=2)Sub1::Solve();
	else if(m==1)Sub2::Solve();
	else if(m==2)Sub3::Solve();
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	rd(c,T);
	while(T--)Solve();
	return 0;
}
