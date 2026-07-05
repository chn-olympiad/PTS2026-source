#include <bits/stdc++.h>
using namespace std;
int c;
int n,m;
inline int read(){
	int k=0,k2=1;
	char c=getchar();
	while(c<'0'||c>'9'){ if(c=='-') k2=-1;c=getchar(); }
	while(c>='0'&&c<='9') k=k*10+c-'0',c=getchar();
	return k*k2;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();
	n=read();
	for(int i=1;i<n;i++){
		int u,v;
		u=read(),v=read();
	}
	m=read();
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		s=read(),t=read(),ox=read(),oy=read(),r=read();
		cout<<((s^t^r)&1)<<"\n";
	}
	return 0;
}

