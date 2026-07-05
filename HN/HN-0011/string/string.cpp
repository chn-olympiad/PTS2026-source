#include<bits/stdc++.h>
using namespace std;
#define MAXN 5005
#define int long long 
const int mod =998244353;
inline int read(){
	int k=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){k=k*10+c-'0';c=getchar();}
	return k*f;
}
inline void write(int x){
	if(x<0)putchar('-');
	if(x<=9){putchar(x+'0');}
	else{write(x/10);putchar(x%10+'0');}
}
signed main(){
	cout<<81*81*81*27*15;
	return 0;
}
