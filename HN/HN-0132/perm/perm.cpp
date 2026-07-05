#include<bits/stdc++.h>
#include "perm.h"
//~ #define int long long
#define qwe(i,l,r)for(int i=(l);i<=(r);++i)
#define ewq(i,l,r)for(int i=(l);i>=(r);--i)
#define mkp make_pair
#define fir first
#define sec second
using namespace std;
const int N=3e4+5;
int Min(int a,int b){
	return a<b?a:b;
}
int Max(int a,int b){
	return a>b?a:b;
}
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){
		f=ch=='-'?-f:f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return f*x;
}
int C;
void init(int c, int t) {
	//~ freopen("perm2.in","r",stdin);
	//~ freopen("data.out","w",stdout);
	C=c;
	return;
}
int m,id[N],k,a[N],rev[N];
//~ int query(int l,int r){
	//~ printf("asd %lld %lld\n",l,r);
	//~ return read();
//~ }
bool v[N];
int c[N];
std::vector<int> perm(int n){
	vector<int>b(n);
	qwe(i,0,n-1)v[i]=0;
	int lst=n+1;
	qwe(i,1,n){
		int x=query(i,n-1);
		if(x!=lst){
			b[i-1]=x;
			v[x]=1;
		}
		c[i]=x;
		lst=x;
		if(x==0){
			k=i-1;
			break;
		}
	}
	lst=n+1;
	ewq(i,n-2,k){
		int x=query(0,i);
		if(x!=lst){
			b[i+1]=x;
			v[x]=1;
		}
		lst=x;
	}
	int l=k-1,r=k+1;
	qwe(i,1,n-1){
		if(v[i])continue;
		while(l>=0&&b[l])--l;
		while(r<n&&b[r])++r;
		if(l>=0&&i>c[l]){
			b[l]=i;
			--l;
		}
		else{
			b[r]=i;
			++r;
		}
	}
	//~ puts("answer");
	//~ qwe(i,0,n-1)cout<<b[i]<<' ';cout<<'\n';
	return b;
}
/*
0 1
7
3 5 2 0 6 4 1
*/

//~ signed main(){
	//~ init(0,1);
	//~ perm(7);
//~ }
/*
考成一坨了
玄德公匡复汉室
吾等应弃暗投明
平定益州
为主公夺龙兴之地
杀尽魏贼
扬主公汉室威名
汉中乃北伐剑锋
文长可敢担太守之责
纵曹贼兵出十万
必嚼碎吞之
（章武三年）
（刘备病逝于白帝城）
（朝野震动）
蜀道艰险，粮草如何运送
北伐空耗国力，不如效仿东吴
五虎仅剩一人，谁敢当北伐先锋
有何不敢！！！
继承先帝遗志
怎能困守不前
嗯～哈！
我，魏延，只进，不退！！！
明年加油
*/

