#include<bits/stdc++.h>
#define rd read()
using namespace std;
int read(){
	int f=1,x=0;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=(x<<3)+(x<<1)+c-'0';
		c=getchar();
	}
	return f*x;
}
int main(){
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	// I can't ** slove ** this question.
	return 0;
}
//freopen("recall.in","w",stdin);
//freopen("recall.out","r",stdout);
//ba rp liu gei you xu yao de ren
//noip2026 rp++ 
//Day-1 yu ji 18 pts,wo mei zhao le.
//lao tian ye a , ni xia * ba , * si wo ba!---<<zai xi yu zhong hu han>> yu hua 
//__ZeroEgg__
//xia bei zi ji de hao hao xue OI!
//Remember to study OI seriously in the next life.

