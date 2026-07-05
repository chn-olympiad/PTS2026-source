#include <cstdio>
#include <algorithm>
#include <vector>
#include <cstring>
#include <cassert>
#define int long long
using namespace std;

void read(int &x){
	x=0;
	int f=1;
	char c=getchar();
	while(!('0'<=c && c<='9')){
		if(c=='-'){
			f=-1;
		}
		c=getchar();
	}
	while('0'<=c && c<='9'){
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	x*=f;
}
int c,t,n,m,nxt[310],prv[310];
int a[310],b[310],dp[310][310][2];
int hlp[310];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(c);
	read(t);
	while(t--){
		read(n);
		read(m);
		int flg=0;
		for(int i=1;i<=n;i++){
			read(a[i]);
			flg^=a[i];
		}
		for(int i=1;i<=m;i++){
			read(b[i]);
			nxt[i]=i%m+1;
			prv[nxt[i]]=i;
			flg^=b[i];
		}
		if(flg){
			printf("No\n");
			continue;
		}
		if(m==1){
			int s=b[1];
			for(int i=1;i<=n;i++){
				s^=a[i];
			}
			if(!s){
				printf("Yes\n");
				for(int i=1;i<n;i++){
					printf("1 ");
				} 
				putchar('\n');
			}else{
				printf("No\n");
			}
			continue;
		}
		if(n<=16 && m<=16){
			for(int i=0;i<(1<<(n-m));i++){
				int l=n,r=n-1;
				for(int j=1;j<=n;j++){
					hlp[++r]=a[j];
				}
				for(int j=0;j<n-m;j++){
					if(i&(1<<j)){
						hlp[--l]=hlp[r]^hlp[r-1];
						r-=2;
					}else{
						hlp[++r]=hlp[l]^hlp[l+1];
						l+=2;
					}
				}
				for(int j=1;j<=m;j++){
					if(hlp[l+j-1]!=b[j]){
						goto die_;
					}
				}
				printf("Yes\n");
				for(int j=0;j<n-m;j++){
					printf("%lld ",((i>>j)&1)+1); 
				}
				putchar('\n');
				goto sk;
				die_:;
			}
			printf("No\n");
			sk:;
			continue;
		}
		if(m==2){
			for(int k=1;k<=m;k++){
				int cur=b[k];
				for(int l=1,r,beg;l<=n;l++){
					int tmp=cur^=a[l];
					for(r=n;r>l;r--){
						if(!tmp){
							if((n-l-r)%3==0 || (r-l)%3==0){
								tmp^=a[r];
								continue;
							}
//							printf("[%lld %lld %lld]",k,l,r);
							if(l<m-r){
								beg=k;
							}else{
								beg=prv[k];
							}
							if((((r-l)%3+abs(n-l-r)%3)&1)!=(beg!=m)){
								continue;	
							}
							printf("Yes\n");
							for(int _=1;_<=n-m;_++){
								printf("1 ");
							}
							putchar('\n');
							goto die;
						}
						tmp^=a[r];
					}
				}
			}
			printf("No\n");
			die:;
			continue;
		}
		printf("No\n");
//		for(int k=1;k<=m;k++){
//			int cur=b[k];
//			for(int l=1,r,beg;l<=n;l++){
//				int tmp=cur^=a[l];
//				for(r=n;r>l;r--){
//					if(!tmp){
//						if((n-l-r)%3==0){
//							tmp^=a[r];
//							continue;
//						}
//						printf("[%lld %lld %lld]",k,l,r);
//						memset(dp,0,sizeof(dp));
//						if(l<m-r){
//							beg=k;
//							dp[k][l+1][(abs(n-l-r)%3)&1]=1;
//						}else{
//							beg=prv[k];
//							dp[k][l+1][(abs(n-l-r)%3)&1]=1;
//						}
//						for(int i=k;i!=prv[k];i=nxt[i]){
//							for(int p=l;p<=r;p++){
//								for(int o=0;o<=1;o++){
//									if(!dp[i][p][o]){
//										continue;
//									}
//									//printf("[%lld %lld %lld]",i,p,o);
//									int ss=0;
//									for(int q=p;q<=r;q++){
//										ss^=a[q];
//										if(ss==b[nxt[i]] && (q-p+1)%3 && (((q-p+1)%3+o)&1)==((i==beg)^(i==m))){
//											//printf("[%lld %lld %lld]",nxt[i],q+1,((q-p+1)%3)&1);
//											dp[nxt[i]][q+1][((q-p+1)%3)&1]=1;
//										}
//									}
//								}
//							}
//						}
//						if(dp[prv[k]][r+1][(prv[k]==beg)^(prv[k]==m)^((abs(n-l-r)%3)&1)]){
//							printf("Yes\n");
//							for(int _=1;_<=n-m;_++){
//								printf("1 ");
//							}
//							putchar('\n');
//							goto die;
//						}
//					}
//					tmp^=a[r];
//				}
//			}
//		}
//		printf("No\n");
//		die:;
	}
	return 0;
} 
