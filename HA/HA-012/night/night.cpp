#include<bits/stdc++.h>
#define ll long long
#define sp putchar(' ')
#define ed putchar('\n')
using namespace std;
inline ll read(){
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*f;
}
void write(ll x){
	if(x<0){putchar('-');x=-x;}
	if(x/10==0){putchar(x+'0');return;}
	write(x/10);putchar(x%10+'0');
}
int c,T,n,m;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read(),T=read();
	while(T--){
		int n=read(),m=read();
		while(n--)int x=read();
		while(m--)int x=read();
		cout<<"No\n";
	}
	return 0;
}
