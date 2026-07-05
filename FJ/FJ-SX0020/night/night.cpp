#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,T,n,m,a[N],b[N],d[N],pre[N];
bool cm;
inline void dfs(int t,int l,int r){
	if(t==n-m+1){
		cm=1;
		for(int i=l,j=1;i<=r;++i,++j)if(a[i]!=b[j])cm=0;
		if(cm){
			puts("Yes");
			for(int i=1;i<=n-m;++i)printf("%d ",d[i]);
			printf("\n");
		}
		return;
	}
	int x=a[l],y=a[l+1];
	a[r+1]=x^y;
	d[t]=1;
	dfs(t+1,l+2,r+1);
	if(cm)return;
	a[l]=x,a[l+1]=y;
	x=a[r],y=a[r-1];
	a[l-1]=x^y;
	d[t]=2;
	dfs(t+1,l-1,r-2);
	if(cm)return;
	a[r]=x,a[r-1]=y;
}
bool f[N][N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;++i)scanf("%d",&a[i]);
		for(int i=1;i<=m;++i)scanf("%d",&b[i]);
		if(n<=16){
			for(int i=1;i<=n;++i)a[n+i]=a[i];
			cm=0;
			dfs(1,n+1,n+n);
			if(!cm)puts("No");
			continue;
		}
		if(m==1){
			int A=0;
			for(int i=1;i<=n;++i)A^=a[i];
			if(A==b[1]){
				puts("Yes");
				for(int i=1;i<n;++i)printf("1 ");
				printf("\n");
			}
			else puts("No");
			continue;
		}
		if(m==2){
			int A=0;
			for(int i=1;i<=n;++i)A^=a[i];
			if(A!=(b[1]^b[2])){
				puts("No");
				continue;
			}
			cm=0;
			for(int l=1;l<=n;++l){
				int B=0;
				for(int r=l;r<=n;++r){
					B^=a[r];
					if(B==b[1]){
						if(l==1&&r==n)continue;
						int X=(r-l+1)%3;
						if(X%3==0)continue;
						int Y=(((l-1)-(n-r))%3+3)%3;
						if(Y%3==0)continue;
						if(Y==1){
							if(X==2){
								puts("Yes");
								int L=l-1,R=n-r;
								while(L+R>1){
									if(L>1){
										printf("1 ");
										L-=2,++R;
									}
									else{
										printf("2 ");
										R-=2,++L;
									}
								}
								L=0,R=r-l+1;
								while(L+R>1){
									if(L>1){
										printf("1 ");
										L-=2,++R;
									}
									else{
										printf("2 ");
										R-=2,++L;
									}
								}
								printf("\n");
								cm=1;
								break;
							}
						}
						else{
							if(X==1){
								puts("Yes");
								int L=l-1,R=n-r;
								while(L+R>1){
									if(L>1){
										printf("1 ");
										L-=2,++R;
									}
									else{
										printf("2 ");
										R-=2,++L;
									}
								}
								L=r-l+1,R=0;
								while(L+R>1){
									if(L>1){
										printf("1 ");
										L-=2,++R;
									}
									else{
										printf("2 ");
										R-=2,++L;
									}
								}
								printf("\n");
								cm=1;
								break;
							}
						}
					}
					if(cm)break;
				}
				if(cm)break;
			}
			if(!cm){
				for(int l=1;l<=n;++l){
					int B=0;
					for(int r=l;r<=n;++r){
						B^=a[r];
						if(B==b[2]){
							if(l==1&&r==n)continue;
							int X=(r-l+1)%3;
							if(X%3==0)continue;
							int Y=(((l-1)-(n-r))%3+3)%3;
							if(Y%3==0)continue;
							if(Y==1){
								if(X==1){
									puts("Yes");
									int L=l-1,R=n-r;
									while(L+R>1){
										if(L>1){
											printf("1 ");
											L-=2,++R;
										}
										else{
											printf("2 ");
											R-=2,++L;
										}
									}
									L=0,R=r-l+1;
									while(L+R>1){
										if(L>1){
											printf("1 ");
											L-=2,++R;
										}
										else{
											printf("2 ");
											R-=2,++L;
										}
									}
									printf("\n");
									cm=1;
									break;
								}
							}
							else{
								if(X==2){
									puts("Yes");
									int L=l-1,R=n-r;
									while(L+R>1){
										if(L>1){
											printf("1 ");
											L-=2,++R;
										}
										else{
											printf("2 ");
											R-=2,++L;
										}
									}
									L=r-l+1,R=0;
									while(L+R>1){
										if(L>1){
											printf("1 ");
											L-=2,++R;
										}
										else{
											printf("2 ");
											R-=2,++L;
										}
									}
									printf("\n");
									cm=1;
									break;
								}
							}
						}
						if(cm)break;
					}
					if(cm)break;
				}
			}
			if(!cm)puts("No");
			continue;
		}
		int A=0;
		for(int i=1;i<=n;++i)A^=a[i];
		int B=0;
		for(int i=1;i<=m;++i)B^=b[i];
		if(A!=B){
			puts("No");
			continue;
		}
		if(m==3){
			int A=0;
			for(int i=4;i<=n;++i)A^=a[i];
			if(!A){
				puts("Yes");
				for(int i=1;i<=n-m;++i)printf("1 ");
				printf("\n");
			}
			else puts("No");
			continue;
		}
		cm=0;
		A=1;
		for(int i=1;i<=n;++i)pre[i]=pre[i-1]^a[i];
		for(int i=n+1;i>3;--i){
			if(i<=n)A^=a[i];
			if(A==1&&((n-i)%3+3)%3==2){
				for(int j=4;j<=i;++j)for(int k=4;k<=m+1;++k)f[j][k]=0;
				f[i][m+1]=1;
				for(int j=i;j>4;--j){
					for(int k=5;k<=m+1;++k){
						if(f[j][k]){
							for(int v=4;v<j;++v){
								if(pre[j-1]^pre[v-1]==b[k-1]&&(j-v)%3==1&&(j-v>=2||k-1==4&&v==4)){
									f[v][k-1]=1;
								}
							}
						}
					}
				}
				if(f[4][4]){
					cm=1;
					puts("Yes");
					for(int i=1;i<=n-m;++i)printf("1 ");
					printf("\n");
					break;
				}
				for(int j=4;j<i;++j){
					if((j-2)%3==1&&pre[j]^pre[3]==0&&f[j+1][4]){
						cm=1;
					puts("Yes");
					for(int i=1;i<=n-m;++i)printf("1 ");
					printf("\n");
					break;
					}
				}
				if(cm)break;
			}
		}
		if(!cm)puts("No");
	}
}
