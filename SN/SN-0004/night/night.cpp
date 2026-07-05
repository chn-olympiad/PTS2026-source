#include <bits/stdc++.h>
using namespace std;
#define il inline
namespace DYC{
namespace FastIO{
	const int LEN=1<<20;
	char buf[LEN],obuf[LEN],*p1=buf,*p2=buf,*p3=obuf;
	il char gc(){return p1==p2&&(p2=(p1=buf)+fread(buf,1,LEN,stdin),p1==p2)?EOF:*p1++;}
	il void flush(){fwrite(obuf,1,p3-obuf,stdout),p3=obuf;}
	il void pc(char x){p3-obuf==LEN?flush():void(),*p3++=x;}
	il void read(int &x){
		char ch=gc();x=0;
		while(ch< '0'||ch> '9')ch=gc();
		while(ch>='0'&&ch<='9')x=(x<<3)+(x<<1)+(ch^48),ch=gc();
	}
	il void read(int &x,auto &...y){read(x),read(y...);}
	il void write(const char *x){while(*x)pc(*x++);}
	il void write(int x){
		short top=0,stk[10];
		do stk[top++]=x%10,x/=10;while(x);
		while(top)pc(stk[--top]|48);
		pc(' ');
	}
}
using namespace FastIO;

const int N=255,M=55;

int o,n,m,chk,a[N],b[N],c[M],_dp[N][N];
bool len1[N],len2[N],dp[N][N];
il void Upd1(int p);
il void Upd2(int p);
il void Upd1(int p){
	if(len1[p])return ;
	len1[p]=1;
	for(int i=1;i<=p;i++)
		if(len1[i]&&i+p<=n)Upd2(i+p);
}
il void Upd2(int p){
	if(len2[p])return ;
	len2[p]=1;
	for(int i=1;i<=p;i++)
		if(len2[i]&&i+p<=n)Upd1(i+p);
}
il void Show1(int p);
il void Show2(int p);
il void Show1(int p){
	if(p==1)return ;
	for(int i=1;i<=n;i++)
		if(len2[i]&&len2[p-i]){
			Show2(i),Show2(p-i);
			return write(1);
		}
}
il void Show2(int p){
	for(int i=1;i<=n;i++)
		if(len1[i]&&len1[p-i]){
			Show1(i),Show1(p-i);
			return write(2);
		}
}
il void Run(){
	read(n,m),chk=0;
	for(int i=1;i<=n;i++)read(a[i]),chk^=a[i];
	for(int i=1;i<=m;i++)read(b[i]),chk^=b[i];
	if(chk)return write("No\n");
	if(m==1){
		write("Yes\n");
		for(int i=1;i<=n-m;i++)write(1);
		return pc('\n');
	}
	if(n<=16){
		int lim=1<<(n-m);
		for(int S=0;S<lim;S++){
			int hd=n+1,tl=n<<1;
			for(int i=hd;i<=tl;i++)c[i]=a[i-hd+1];
			for(int p=0;p<n-m;p++){
				if(S>>p&1)c[hd-1]=c[tl]^c[tl-1],hd--,tl-=2;
				else      c[tl+1]=c[hd]^c[hd+1],hd+=2,tl++;
			}
			bool fl=1;
			for(int i=hd;i<=tl;i++)if(c[i]!=b[i-hd+1]){fl=0;break;}
			if(fl){
				write("Yes\n");
				for(int p=0;p<n-m;p++)write((S>>p&1)+1);
				return pc('\n');
			}
		}
		return write("No\n");
	}
	if(7<=o&&o<=11){
		for(int i=1;i<=n;i++)a[i]^=a[i-1];
		for(int i=0;i<=m;i++)for(int p=0;p<=n;p++)dp[i][p]=0;
		dp[0][0]=1;
		for(int i=1;i<=m;i++)for(int p=0;p<=n;p++){
			if(!dp[i-1][p])continue;
			for(int len=1;len<=n;len++)
				if(len1[len]&&(a[p+len]^a[p])==b[i])
					dp[i][p+len]=1,_dp[i][p+len]=len;
		}
		if(dp[m][n]){
			write("Yes\n");
			int cnt=0;
			for(int i=m,p=n;i>=4;i--){
				int len=_dp[i][p];
				for(int j=1;j<=len;j++)
					if(len2[j]&&len2[len-j]){
						Show2(j),Show2(len-j);
						break;
					}
				p-=len,cnt++;
			}
			for(int i=1;i<=cnt;i++)write(1);
			pc('\n');
		}else write("No\n");
	}
}

int T;
il void main(){
	freopen("night.in" ,"r",stdin );
	freopen("night.out","w",stdout);
	n=250,Upd1(1);
	for(read(o,T);T;T--)Run();
}}
int main(){DYC::main(),DYC::flush();}

