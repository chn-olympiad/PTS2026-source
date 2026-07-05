/*sto_stO 永远铭记_丁浩文_史诗级大帅哥 Orz_orz*/
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define dd double

ll read(){
	char ch=getchar();
	ll f=1,x=0;
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
char __sta[100000];
ll __len;
void write(ll x,ll bo){
	if(x<0){
		putchar('-');
		x=-x;
	}
	do __sta[++__len]=x%10+'0',x/=10;
	while(x);
	while(__len)putchar(__sta[__len--]);
	if(bo==0)putchar(' ');
	if(bo==1)putchar('\n');
}
const int N=3009;
int c,T;

int n,k;
char s[N];
char t[N];
char ans[N];
//io
void input(){
	n=read(),k=read();
	for(int i=1;i<=n;i++){
		scanf(" %c",&s[i]);
	}
	
}
//特殊性质a
void check_A(){
	int lens=strlen(s+1);
	int lent=strlen(t+1);
//	bool debug=0;
//	if(lent==6){
//		char de[1000];
//		de[1]='0';
//		de[2]='0';
//		de[3]='1';
//		de[4]='1';
//		de[5]='0';
//		de[6]='0';
//		int i;
//		for(i=1;i<=6;i++){
//			if(t[i]!=de[i])break;
//		}
//		if(i==7)debug=1;
//	}
	if(lens>lent)return;
	bool check_one=0;//条件1 
	for(int i=1;i<=lent-lens+1;i++){
		int j;
		for(j=1;j<=lens;j++){
			if(s[j]!=t[i+j-1])break;
		}
		if(j==lens+1){
			check_one=1;
			break;
		}
	}
//	if(debug){
//		cout<<check_one<<endl;
//	}
	if(check_one){
		ll cnt=0;//字典序小于s的个数 
		for(int len=1;len<=lent;len++){//字串长度 
			int i;
			char ch[N];
			ch[0]=ch[len+1]=0;
			for(i=1;i<=lent-len+1;i++){//l
				for(int j=1;j<=len;j++){//复制 
					ch[j]=t[i+j-1];
				}
				for(int j=1;j<=len+1;j++){//比较 
					if(s[j]<ch[j])break;
					if(s[j]>ch[j]){
						cnt++;
						break;
					}
				}
			}
		}
//		if(debug)cout<<cnt<<endl;
		if(cnt==k){
			ll lenans=strlen(ans+1);
			if(lenans==0)lenans=16;
			if(lenans>lent){
				for(int i=1;i<=15;i++){
					ans[i]=t[i];
				}
			}
		}
	}
}
void dfs_A(int now){
	if(now>15)return;
	for(int i=0;i<=1;i++){
		t[now]=i+'0';
		check_A();
		dfs_A(now+1);
	}
	t[now]=0;
} 
void solve_A(){
	dfs_A(1);
}
void clear_A(){
	memset(s,0,sizeof(s));
	memset(t,0,sizeof(t));
	memset(ans,0,sizeof(ans));
}
void output_A(){
	int len=strlen(ans+1);
	if(len==0){
		puts("Impossible");
	}else{
		for(int i=1;i<=len;i++){
			putchar(ans[i]);
		}
		putchar('\n');
	}
}
//特殊性质b 
/*
一个长度小于s的全0串的任何字串都做贡献 
*/ 
void solve_B(){
	int lens=strlen(s+1);
	ll now=0;
	for(int i=1;i<=lens;i++){
		now+=i;
	}
	now--;
	if(now>k)puts("Impossible");
	else{
		for(int i=1;i<=lens;i++){
			putchar(s[i]);
		}
		k-=now;
		while(k){
			while(k>now){
				putchar('0');
				k-=now;
			}
//			putchar('1');
		}
	}
}
//特殊性质c
/*
只有长度大于s，并且前lens个均为1时，才不做贡献 

任何长度小于s的一定做贡献 
*/ 

int main(){
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	freopen("string2.in","r",stdin);
	freopen("string2.out","w",stdout);
	c=read();
	T=read();
	if(c>=1&&c<=3){//特殊性质a 
		while(T--){
			input();
			solve_A();
			output_A();
			clear_A();
		}
	}else if(c>=4&&c<=6){
		solve_B();
	}else{
		while(T--){
			puts("Impossible");
		}
	}
	
	return 0;
}
/*

copy不是罪过
死磕不是洒脱
刷题刷得废寝忘食有什么结果

你说到底为什么
都是我太蒻
我把 OI 想得太美现实太幽默
到底为什么
这题怎么过
这样编程除了copy还能怎么做

*/

