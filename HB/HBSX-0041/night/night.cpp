#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
const int N=250;
int read(){
	int res=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		res=(res<<3)+(res<<1)+ch-'0';
		ch=getchar();
	}
	return res*f;
}
int n,m,a[N],b[N];
int ops[N],tmp[N];
bool check(){
	for(int i=1;i<=n;i++) tmp[i+50]=a[i];
	int l=51,r=50+n;
	for(int i=1;i<=n-m;i++){
		if(ops[i]==1){
			r++;
			tmp[r]=tmp[l]^tmp[l+1];
			l+=2;
		}else{
			l--;
			tmp[l]=tmp[r]^tmp[r-1];
			r-=2;
		}
	}
	for(int i=1,j=l;i<=m;i++,j++){
		if(tmp[j]!=b[i]) return false;
	}
	return true;
}
bool dfs(int d){
	if(d==n-m+1){
		bool flag=check();
		if(flag){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("%d ",ops[i]);
			puts("");
		}
		return flag;
	}
	ops[d]=1;
	if(dfs(d+1)) return true;
	ops[d]=2;
	if(dfs(d+1)) return true;
	return false;
}
void solve_n(){
	if(dfs(1)) return;
	printf("No\n");
}
void solve_half(){
	int res=0;
	for(int i=1;i<=n;i++) res^=a[i];
	for(int i=1;i<=m;i++) res^=b[i];
	if(res!=0) printf("No\n");
	else{
		printf("Yes\n");
		for(int i=1;i<=n-m;i++) printf("%d ",i%2+1);
		puts("");
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),T=read();
	while(T--){
		n=read(),m=read();
		for(int i=1;i<=n;i++) a[i]=read();
		for(int i=1;i<=m;i++) b[i]=read();
		if(c<=2) solve_n();
		else solve_half();
	}
	return 0;
}
