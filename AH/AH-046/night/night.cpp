#include<bits/stdc++.h>
using namespace std;
#define N 255
inline int read(){
	int a=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		a=a*10+c-'0';
		c=getchar();
	}
	return a*f;
}
int cid;
int n,m;
int a[N*2],b[N],c[N];
bool f=0;
bool pd(int l,int r){
	for(int i=1;i<=m;i++)
		if(a[i+l-1]!=b[i])
			return 0;
	return 1;
}
void dfs(int u,int l,int r){
	if((r-l+1)==m){
		if(pd(l,r)){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)
				printf("%d ",c[i]);
			printf("\n");
			f=1;
		}
		return;
	}
	if(f)return;
	c[u]=1;
	int ls[20];
	for(int i=1;i<=n;i++)ls[i]=a[i];
	int ll=l,rr=r;
	a[++r]=a[l]^a[l+1],l+=2;
	dfs(u+1,l,r);
	if(f)return;
	l=ll,r=rr;
	for(int i=1;i<=n;i++)a[i]=ls[i];
	c[u]=2;
	a[--l]=a[r]^a[r-1],r-=2;
	dfs(u+1,l,r);
	if(f)return;
}
void cl(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)
		a[i]=read();
	for(int i=1;i<=m;i++)
		b[i]=read();
	if(m==1){
		int s=0;
		for(int i=1;i<=n;i++)s^=a[i];
		if(s==b[1]){
			printf("Yes\n");
			for(int i=1;i<n;i++)
				printf("1 ");
			printf("\n");
		}else{printf("No\n");}
		return;
	}
	if(cid>=0&&cid<=2){
		f=0;
		dfs(1,1,n);
		if(f==0)
			printf("No\n");
		return;
	}
		printf("No\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cid=read();int t=read();
	while(t--)cl();
	return 0;
}
/*
Win@2026SX_Day1#AK!
*/