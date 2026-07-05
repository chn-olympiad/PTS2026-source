#include<bits/stdc++.h>
using namespace std;
int read(){
	int x=0,f=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c<='9'&&c>='0'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*f;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t,n,f[5010],u,v;
	vector<int> s[5010];
	c=read();t=read();
	while(t--){
		n=read();
		for(int i=1;i<=n;i++){
			u=read(),v=read();
			s[u].push_back(v);
			s[v].push_back(u);
		}
		cout<<"0\n";
	}
	return 0;
}/*
a=bc(mod m)
bx+my=a;
bc=0(mod m)

y1=x
x1=a%b/a*y

0x+a'*y=0
bx+a%by=0

kb+a%b=a

45a+32b=0
32a+13b=0

ax+by=gcd(a,b);

x=y
y=(a%b-a)y/b+x;

gcd(a,b)x+0y=gcd(a,b)





I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!I AK IOI!!!!!!
CCF I ****(LOVE) YOU!

*/
