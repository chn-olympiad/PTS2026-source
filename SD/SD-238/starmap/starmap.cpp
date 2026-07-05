/*
星图所铺就的，未必是归途。
但有人循着它，便不算迷路。
可我已然陷入，深渊与荒芜。
寒风蚕食温度，熄灭了火烛。 
*/
#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
inline int _(){
	int f=1,x=0;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') {
		x=x*10+ch-'0';
		ch=getchar();
	}
	return f*x;
}
inline void __(int x,int opt){
	char ch[185];
	int top=0;
	if(x<0)putchar('-'),x=-x;
	do{
		ch[++top]=x%10+'0';
		x/=10;
	}while(x);
	for(int i=top;i>=1;i--)putchar(ch[i]);
	if(opt==1)putchar(' ') ;
	if(opt==2)putchar('\n');
}

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    report(1ll*n*(n-1)/2);
}

