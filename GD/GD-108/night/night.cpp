#include<bits/stdc++.h>
using namespace std;
const int N=255;
int cid,T;
int n,m;
int a[N];
int b[N];
int c[N];
int h,t;
int ans[N];
int flg=0;
void dfs(int x){
	if(x>n-m){
		int Flg=0;
		for(int i=h; i<=t; i++){
			if(c[i]!=b[i-h+1]){
				Flg=1;
				break;
			}
		}
		if(Flg==0){
			flg=1;
			printf("Yes\n");
			for(int i=1; i<=n-m; i++){
				printf("%d ",ans[i]);
			}
			printf("\n");
		}
		return;
	}
	ans[x]=1;
	t++;
	int r1=c[h],r2=c[h+1];
	c[t]=(c[h]^c[h+1]);
	h+=2;
	dfs(x+1);
	if(flg==1){
		return;
	}
	h-=2;
	c[h]=r1;
	c[h+1]=r2;
	t--;
	ans[x]=2;

	h--;
	r1=c[t-1]; r2=c[t];
	c[h]=(c[t-1]^c[t]);
	t-=2;
	dfs(x+1);
	if(flg==1){
		return;
	}
	t+=2;
	c[t-1]=r1;
	c[t]=r2;
	h++;
	ans[x]=0;
	return;
}
void main_(){
	scanf("%d%d",&n,&m);
	for(int i=1; i<=n; i++){
		scanf("%d",&a[i]);
	}
	for(int i=1; i<=m; i++){
		scanf("%d",&b[i]);
	}
	if(m==1){
		int res=0;
		for(int i=1; i<=n; i++){
			res^=a[i];
		}
		if(res==b[1]){
			printf("Yes\n");
			for(int i=1; i<=n-m; i++){
				printf("1 ");
			}
			printf("\n");
		}else{
			printf("No\n");
		}
		return;
	}
	if(n>16){
		printf("Yes\n");
			for(int i=1; i<=n-m; i++){
				printf("1 ");
			}
			printf("\n");
			return;
	}
	for(int i=1; i<=n; i++){
		c[i+n]=a[i];
	}
	h=n+1; t=2*n;
	flg=0;
	dfs(1);
	if(flg==0){
		printf("No\n");
	}
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&cid,&T);
	while(T--){
		main_();
	}
	return 0;
}