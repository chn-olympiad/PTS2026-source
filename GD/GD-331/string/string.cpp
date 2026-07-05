#include<bits/stdc++.h>
#define NO {puts("Impossible");return;}
#define OK {puts("");return;}
using namespace std;
const int MAXN=4e2+10,INF=1e9;
int n,fw,T,k;
char ch[MAXN];
string s,t,g;
int pd(string A,string B){
	int Len=min(A.size(),B.size());
	for(int i=0;i<Len;i++){
		if(A[i]>B[i]) return 0;
		if(A[i]<B[i]) return 1;
	}
	return A.size()<B.size();
}
int dfs(int x,int y){
	if(x>=y){
		int Ans=0,sum=0;
		for(int l=0;l<x;l++){
			g="";
			for(int r=l;r<x;r++){
				g=g+t[r],sum+=pd(g,s);
				if(g==s) Ans=1;
				if(sum>k) return 0;
			}
		}
		return (Ans&&sum==k);
	}
	int flg=0;
	t[x]='0',flg|=dfs(x+1,y);
	if(flg) return 1;
	t[x]='1',flg|=dfs(x+1,y);
	return flg;
}
int js(int x,int y){
	if(!x) return 0;
	if(x<y||y>n-1) return 1+js(x,1);
	x-=y;
	return 1+js(x,y+1);
}
void print(int x,int y){
	if(!x) return;
	if(x<y) putchar('1'),print(x,1);
	else putchar('0'),x-=y,print(x,y+1);
}
void work(){
	scanf("%d%d%s",&n,&k,ch+1),s=t="";
	if(fw>=4&&fw<=6){
		k-=(n+1)*n/2-1;
		if(k<0) NO;
		printf("%s",ch+1);
		if(!k) OK;
		int minn=INF,id=0,G=0,P=0,tot=0;
		while(k>=n-1){
			++tot,k-=n-1;
			if(k<n*100){
				G=js(k,1)+tot;
				if(G<minn) minn=G,id=k,P=tot;	
			}
		}
		if(!k){
			for(int i=1;i<=tot;i++) putchar('0');
			OK;
		}
		for(int i=1;i<=P;i++) putchar('0');
		putchar('1'),print(id,1);OK;
	}
	if(n<=15){
		for(int i=1;i<=n;i++) s=s+ch[i],t=t+'0';
		for(int i=n;i<=15;i++,t=t+'0'){
			if(dfs(0,i)){
				cout<<t;
				OK;	
			}
		}
		NO;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&fw,&T);
	while(T--) work();
	return 0;
}
