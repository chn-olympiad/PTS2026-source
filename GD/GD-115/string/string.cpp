#include<bits/stdc++.h>
#define gc getchar
#define pc putchar
using namespace std;
const int sz=200;
int c,T,n,k;
char ch;
bool s[sz+5];
int cmp(bool *s1,int l1,bool *s2,int l2){
	for(int i=0;i<min(l1,l2);i++)
		if(s1[i]!=s2[i]) return s1[i]<s2[i];
	if(l1==l2) return -1;
	return l1<l2;
}
int m;
bool t[sz+5];
bool fd;
bool ck(){
	bool fl=0;
	for(int i=1;i<=m-n+1;i++)
		if(cmp(s+1,n,t+i,n)==-1)
			{fl=1;break;}
	if(!fl) return 0;
	int cnt=0;
	for(int i=1;i<=m;i++)
		for(int j=i;j<=m;j++)
			if(cmp(t+i,j-i+1,s+1,n)==1)
				++cnt;
	return (cnt==k);
}
void dfs(int x){
	if(fd) return;
	if(x==m+1){
		if(ck()){
			for(int i=1;i<=m;i++) pc(t[i]+'0');
			pc('\n'),fd=1;
		}
		return;
	}
	t[x]=0,dfs(x+1);
	t[x]=1,dfs(x+1);
}
const int mx=15;
void solve1(){
	fd=0,m=n;
	while(m<=mx){
		dfs(1);
		if(fd) break;
		++m;
	}
	if(!fd) printf("Impossible\n");
}
const int ksz=2000;
const int inf=1e9;
int dp[ksz+5],cn[ksz+5],p[ksz+5];
int ans[ksz+5],cnt;
void solve2(){
	for(int i=1;i;i++){
		if(i<n) cn[i]=i*(i+1)/2;
		else cn[i]=(2*i-n+2)*(n-1)/2;
		if(cn[i]>k) break;
	}
	if(n*(n+1)/2-1>k) printf("Impossible\n");
	else{
		cnt=0;
		for(int i=0;i<=k;i++) dp[i]=inf;
		for(int i=n;cn[i]<=k;i++) dp[cn[i]]=i,p[cn[i]]=i;
		for(int i=cn[n];i<=k;i++)
			for(int j=1;cn[j]<=i;j++)
				if(dp[i-cn[j]]+j+1<dp[i]){
					dp[i]=dp[i-cn[j]]+j+1;
					p[i]=j;
				}
		while(k){
			ans[++cnt]=p[k];
			k-=cn[p[k]];
		}
		for(int i=cnt;i;i--){
			for(int j=1;j<=ans[i];j++) pc('0');
			if(i!=1) pc('1');
		}
		pc('\n');
	}
}
void solve(){
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;i++){
		do ch=gc(); while(ch!='0'&&ch!='1');
		s[i]=(ch&1);
	}
	if(c<=3) solve1();
	else if(c<=6) solve2();
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--) solve();
	fclose(stdin);
	fclose(stdout);
	return 0;
}
