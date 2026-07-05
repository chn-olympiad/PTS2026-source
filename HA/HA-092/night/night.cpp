#include <bits/stdc++.h>
using namespace std;
const int N=105;
int n,m,a[N],b[N],ans[N],c[N],flag;
void clear(){
	for(int i=1;i<=n;i++)ans[i]=0;
	flag=0;return;
}
void check(){
	int l=n+1,r=2*n;
	for(int i=1;i<=n;i++)c[n+i]=a[i];
	for(int i=1,tmp;i<=n-m;i++){
		if(ans[i]==1){
			tmp=c[l]^c[l+1];
			c[++r]=tmp,l+=2;
		}else{
			tmp=c[r]^c[r-1];
			c[--l]=tmp,r-=2;
		}
	}
	for(int i=0;i<m;i++){
		if(c[l+i]!=b[1+i]){
			return;
		}
	}
	flag=1;
	return;
}
void dfs(int x){
	if(x==n-m+1)check();
	else{
		ans[x]=1;
		dfs(x+1);
		if(flag)return;
		ans[x]=2;
		dfs(x+1);
		if(flag)return;
		ans[x]=0;
	}
	return;
}
void work(){
	scanf("%d %d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",a+i);
	for(int i=1;i<=m;i++)scanf("%d",b+i);
	if(n==m){
		for(int i=1;i<=n;i++){
			if(a[i]!=b[i]){
				printf("No\n");
				return;
			}
		}
		printf("Yes\n");
		printf("\n");
	}else if(m==1){
		int sum=0;
		for(int i=1;i<=n;i++)sum^=a[i];
		if(sum!=b[1])printf("No\n");
		else{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++){
				printf("1");
				if(i!=n-m)printf(" ");
			}
			printf("\n");
		}
	}else{
		dfs(0);
		if(flag){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++){
				printf("%d",ans[i]);
				if(i!=n-m)printf(" ");
			}
			printf("\n");
		}else{
			printf("No\n");
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--)work(),clear();
	return 0;
} 
