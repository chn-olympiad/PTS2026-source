#include<bits/stdc++.h>
using namespace std;
const int N=55;
int cid,T;
int n,k;
char s[N];
int a[N];
int flg;
struct arr{
	int a[N];
	int len;
}b[N*N],c;
int tot;
int operator !=(arr x,arr y){
	if(x.len!=y.len) return 1;
	for(int i=1; i<=x.len; i++){
		if(x.a[i]!=y.a[i]){
			return 1;
		}
	}
	return 0;
}
int cmp(arr x,arr y){
	for(int i=1; i<=min(x.len,y.len); i++){
		if(x.a[i]!=y.a[i]){
			return x.a[i]<y.a[i];
		}
	}
	return x.len<y.len;
}
void dfs(int x,int lim){
	if(x>lim){
		tot=0;
		for(int i=1; i<=lim; i++){
			for(int j=i; j<=lim; j++){
				tot++;
				b[tot].len=j-i+1;
				for(int k=i; k<=j; k++){
					b[tot].a[k-i+1]=a[k];
				}
			}
		}
		sort(b+1,b+tot+1,cmp);
		for(int i=1; i<=tot; i++){
			if(cmp(b[i],c)) continue;
			if(b[i]!=c){
				return;
			}
			if(i-1!=k){
				return;
			}
			flg=1;
			return;
		}
		return;
	}
	a[x]=0;
	dfs(x+1,lim);
	if(flg){
		return;
	}
	a[x]=1;
	dfs(x+1,lim);
	if(flg){
		return;
	}
	a[x]=0;
	return;
}
void main_(){
	scanf("%d%d",&n,&k);
	scanf("%s",s+1);
	if(4<=cid&&cid<=6){
		for(int l=1; ; l++){
			if((l+l-n+2)*(n-1)/2>k) break;
			if((l+l-n+2)*(n-1)/2==k){
				for(int i=1; i<=l; i++){
					printf("0");
				}
				printf("\n");
				return;
			}
		}
		printf("Impossible\n");
		return;
	}
	c.len=n;
	for(int i=1; i<=n; i++){
		c.a[i]=s[i]-'0';
	}
	flg=0;
	for(int i=n; i<=15; i++){
		dfs(1,i);
		if(flg==1){
			for(int j=1; j<=i; j++){
				printf("%d",a[j]);
			}
			printf("\n");
			return;
		}
	}
	printf("Impossible\n");
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&cid,&T);
	while(T--){
		main_();
	}
	// printf("%d\n",clock());
	return 0;
}