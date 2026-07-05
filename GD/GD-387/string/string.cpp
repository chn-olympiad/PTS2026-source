#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int N=205,K=3005,inf=3e7;
int c,T,n,k,s,l,r;
char ch[N],a[4*K+N],ans[4*K+N];
void upd(){
	s=r-l+1;
	for(int i=1,j=l;j<=r;i++,j++) ans[i]=a[j];
	return;
}
bool chk(int x,int y){
	for(int i=x,j=1;i<=y&&j<=n;i++,j++){
		if(a[i]<ch[j]) return 1;
		if(a[i]>ch[j]) return 0;
	}
	if(y-x+1<n) return 1;
	return 0;
}
void dfs(int x,int y){
	if(y<0||x>=s||x>15) return;
	if(!y){
		upd();
		return;
	}
	int jl=0;
	a[--l]='0';
	for(int i=l;i<=r;i++) if(chk(l,i)) y--,jl++;
	dfs(x+1,y),y+=jl,l++;
	a[--l]='1',jl=0;
	for(int i=l;i<=r;i++) if(chk(l,i)) y--,jl++;
	dfs(x+1,y),y+=jl,l++;
	a[++r]='0',jl=0;
	for(int i=l;i<=r;i++) if(chk(i,r)) y--,jl++;
	dfs(x+1,y),y+=jl,r--;
	a[++r]='1',jl=0;
	for(int i=l;i<=r;i++) if(chk(i,r)) y--,jl++;
	dfs(x+1,y),y+=jl,r--;
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&k);
		scanf("%s",ch+1);
		if(n==1&&k>0&&ch[1]=='0'){
			printf("Impossible\n");
			continue;
		}
		for(int i=k+1,j=1;j<=n;i++,j++) a[i]=ch[j];
		l=k+1,r=k+n,s=inf;
		for(int i=l;i<=r;i++) for(int j=i;j<=r;j++) k-=(chk(i,j));
		if(k<0){
			printf("Impossible\n");
			continue;
		}
		dfs(n,k);
		if(s<inf) for(int i=1;i<=s;i++) putchar(ans[i]);
		else printf("Impossible");
		puts("");
	}
	return 0;
}
