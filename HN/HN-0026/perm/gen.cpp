#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-f;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
int buf[1<<10];
inline void print(int x,char ch=' '){
	if(x<0) putchar('-'),x=-x;
	int tot=0;
	do{
		buf[++tot]=x%10;
		x/=10;
	}while(x);
	for(int i=tot;i;i--)
		putchar(buf[i]+'0');
	putchar(ch);
}
const int N=200;
mt19937 rd(time(0));
int T=200;
int n,p[N+5];
signed main(){
	cout<<0<<" "<<T<<endl;
	while(T--){
		n=N;
		cout<<n<<endl;
		for(int i=1;i<=n;i++) p[i]=i-1;
		shuffle(p+1,p+n+1,rd);
		for(int i=1;i<=n;i++) cout<<p[i]<<" ";
		cout<<endl;
	}
	return 0;
}