#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int BUF=1<<20;
char buf[BUF],*p1=buf,*p2=buf;
inline char gc(){
	if(p1==p2)
		p2=(p1=buf)+fread(buf,1,BUF,stdin);
	return p1==p2?EOF:*p1++;
}
template<class T=int>
T read(T&&x=0){
	x=0;
	int fg=1;
	char c=gc();
	while(!isdigit(c)&&c!=EOF)
		fg-=(c=='-')<<1,c=gc();
	while(isdigit(c)&&c!=EOF)
		x=(x<<1)+(x<<3)+(c^48),c=gc();
	return x*=fg;
}
template<class T=string>
T reads(T&&x=""){
	x="";
	char c=gc();
	while((c==' '||c=='\n')&&c!=EOF)
		c=gc();
	while(c!=' '&&c!='\n'&&c!=EOF)
		x.push_back(c),c=gc();
	return x;
}
const int N=255;
int a[N],b[N];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),t=read();
	while(t--){
		int n=read(),m=read();
		int sa=0,sb=0;
		for(int i=1;i<=n;i++)
			sa^=read(a[i]);
		for(int i=1;i<=m;i++)
			sb^=read(b[i]);
		if(sa!=sb){
			cout<<"No\n";
		}
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
				cout<<1<<" \n"[i==n-m];
		}
	}
}