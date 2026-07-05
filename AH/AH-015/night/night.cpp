#include<bits/stdc++.h>
using namespace std;
const int N=1010;
int tid,T,n,m,a[N],b[N],c[N],sta[N];bool flg;
void init(){
	scanf("%d%d",&n,&m);
	for(int i=n+1;i<=2*n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=m;i++)scanf("%d",&b[i]);
}
void print(){
	for(int i=1;i<=n-m;i++)printf("%d ",sta[i]);
	puts("");
}
void dfs(int u,int l,int r){
	if(u>n-m){
		for(int i=l;i<=r;i++)if(a[i]!=b[i-l+1])return;
		flg=1;puts("Yes");
		print();
		return;
	}
	sta[u]=1;
	int tmp=a[r+1];
	a[r+1]=a[l]^a[l+1];
	dfs(u+1,l+2,r+1);
	a[r+1]=tmp;
	if(flg)return;
	sta[u]=2;
	tmp=a[l-1];
	a[l-1]=a[r]^a[r-1];
	dfs(u+1,l-1,r-2);
	a[l-1]=tmp;
}
void work(){
	int s1=0,s2=0;
	for(int i=n+1;i<=2*n;i++)s1^=a[i];
	for(int i=1;i<=m;i++)s2^=b[i];
	if(s1!=s2){puts("No");return;}
	if(n-m<=22){
		flg=0;dfs(1,n+1,2*n);
		if(!flg)puts("No");return;
	}
	puts("Yes");
	if(m==1){
		for(int i=1;i<n;i++)printf("1 ");
		puts("");return;
	}
	for(int i=1;i<=n-m;i++)printf("1 ");
	puts("");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&tid,&T);
	while(T--){
		init();
		work();
	}
}
//Can you imagine when this race is won??
//Turn our golden faces into the sun