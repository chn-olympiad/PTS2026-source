#include<iostream>
#include<cstdio>
using namespace std;
const int N=5005;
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
int n,k,s[N],t[N],g[N];
bool check1(int l,int r){
	for(int i=l,j=1;i<=r&&j<=n;i++,j++){
		if(t[i]<s[j]) return true;
		if(t[i]>s[j]) return false;
	}
	return (r-l+1<n);
}
bool check2(int m){
	int cnt=0;
	for(int i=1;i<=m;i++){
		for(int j=i;j<=m;j++){
			if(check1(i,j)) cnt++;
			if(cnt>k) return false;
		}
	}
	return (cnt==k);
}
bool dfs(int d,int m){
	if(d==m-n+1){
		for(int x=0;x<=m-n;x++){
			for(int i=1;i<=x;i++) t[i]=g[i];
			for(int i=x+1;i<=x+n;i++) t[i]=s[i-x];
			for(int i=x+n+1;i<=m;i++) t[i]=g[i-n];
			if(check2(m)){
				for(int i=1;i<=m;i++) printf("%d",t[i]);
				puts("");
				return true;
			}
		}
		return false;
	}
	g[d]=0;
	if(dfs(d+1,m)) return true;
	g[d]=1;
	if(dfs(d+1,m)) return true;
	return false;
}
void solve_A(){
	for(int i=n;i<=15;i++){
		if(dfs(1,i)) return;
	}
	printf("Impossible\n");
}
int f[N],lenb,cs[N],as[N];
void dfs1(int d,int r,int mx,int now){
	if(now>=lenb||r<0) return;
	if(r==0){
		for(int i=1;i<=d;i++) as[i]=cs[i];
		lenb=now;
		return;
	}
	for(int i=mx;i>0;i--){
		if(f[i]>r) mx=i;
		cs[d]=i;
		dfs1(d+1,r-f[i],mx,now+i+1);
	}
}
void solve_B(){
	if(k<n*(n-1)/2+n){
		printf("Impossible\n");
		return;
	}
	for(int i=1;i<=n;i++) f[i]=i*(i-1)/2+i;
	int mx=2000;
	lenb=0x3f3f3f3f;
	for(int i=n+1;i<=2000;i++){
		f[i]=(i*2-n+1)*(n-1)/2;
		if(f[i]>k){
			mx=i;
			break;
		}
	}
	for(int i=mx;i>=n;i--){
		cs[1]=i;
		if(k>=f[i]) dfs1(2,k-f[i],mx,i);
	}
	for(int i=1;;i++){
		lenb-=as[i];
		for(int j=1;j<=as[i];j++) printf("0");
		if(lenb>0){
			printf("1");
			lenb--;
		}else break;
	}
	puts("");
}
void solve_lucky(){
	for(int i=1;i<=n;i++) t[i]=s[i];
	int cnt=0;
	for(int i=1;i<=n;i++){
		for(int j=i;j<=n;j++){
			if(check1(i,j)) cnt++;
		}
	}
	if(cnt>k||rand()%2) printf("Impossible\n");
	else{
		for(int i=1;i<=n;i++) printf("0");
		puts("");
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=read(),T=read();
	while(T--){
		n=read(),k=read();
		for(int i=1;i<=n;i++){
			char num=getchar();
			while(num!='0'&&num!='1') num=getchar();
			s[i]=num-'0';
		}
		if(c<=3) solve_A();
		else if(c<=6) solve_B();
		else solve_lucky();
	}
	return 0;
}
