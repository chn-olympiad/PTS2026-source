#include<bits/stdc++.h>
#define LL long long
using namespace std;
inline LL read(){
	LL x=0;
	bool t=0;
	char ch=getchar();
	while(ch<'0'||ch>'9')t|=(ch=='-'),ch=getchar();
	while(ch>='0'&&ch<='9')x=x*10+(ch^48),ch=getchar();
	return t?-x:x;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	return 0;
}