#include<bits/stdc++.h>
using namespace std;
const int maxn=205;
int D,T;

int n,k;
char s[maxn];

void input(){scanf("%d%d%s",&n,&k,s+1);}

char t[maxn];
int flag;
void check(){
	int m=strlen(t+1);
	if(m<n)return;
	int res=0;
	for(int i=1;i<=m-n+1;++i){
		int cnt=0;
		for(int j=i;j<=i+n-1;++j){
			if(s[j-i+1]==t[j])++cnt;
		}
		if(cnt==n)res=1;
	}
	if(!res)return;
	res=0;
	for(int i=1;i<=m;++i){
		int eq=0;
		for(int j=i;j<=m;++j){
			if(!eq){
				if(j-i+1>n)break;
				if(s[j-i+1]<t[j])break;
				else if(s[j-i+1]>t[j])eq=1;
			}
			if(!eq&&j-i+1<n)++res;
			else if(eq)++res;
		}
	}
	if(res==k)flag=1;
}
void gen(int x){
	if(flag)return;
	check();
	if(flag)return;
	if(x<=15){
		t[x+1]='0';
		t[x+2]=0;
		gen(x+1);
		if(flag){
			return;
		}
		t[x+1]='1';
		t[x+2]=0;
		gen(x+1);
		if(flag){
			return;
		}
		t[x+1]=0;
	}
}
void solveA(){
	flag=0;
	gen(0);
	if(flag)printf("%s\n",t+1);
	else puts("Impossible");
}
void solveB(){
	int res=k-n*(n+1)/2+1;
	if(res<0)puts("Impossible");
	else{
		printf("%s",s+1);
		for(int i=0;i<res;++i)putchar('1'),putchar('0');
		puts("");
	}
}

int dp[maxn][maxn];
void solveC(){
	int m=(k-(n*(n+1)/2-1))/(n-1);
	if(m*(n-1)==(k-(n*(n+1)/2-1))){
		if(m<n)return puts("Impossible"),void();
		for(int i=0;i<m;++i)putchar('1');
		puts("");
	}else{
		for(int i=1;i<maxn;++i){
			
		}
	}
}

void solveD(){
	int p=0;for(int i=1;i<=n;++i)if(s[i]=='0')p=i;
	int res=k-(n+p*(p-1)/2-1);
	if(res<0)return puts("Impossible"),void();
	if(p>1){
		printf("%s",s+1);
		for(int i=0;i<res;++i)putchar('0'),putchar('1');
		puts("");
	}else{
		printf("%s",s+1);
		for(int i=0;i<res;++i){
			putchar('1');
			if(i%(n-1)==0){
			putchar('1');
				putchar('0');
//				if(i<res-1)putchar('1');
			}
		}
		puts("");
	}
}



int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&D,&T);
	while(T--){
		input();
		if(D<=3)solveA();
		else if(D<=6)solveB();
		else if(D<=9)solveC();
		else if(D<=12)solveD();
	}
}
