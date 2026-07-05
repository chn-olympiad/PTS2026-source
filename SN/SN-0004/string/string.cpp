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
	il void read(string &x){
		char ch=gc();x="";
		while(ch!='0'&&ch!='1')ch=gc();
		while(ch=='0'||ch=='1')x+=ch,ch=gc();
	}
	il void read(auto &x,auto &...y){read(x),read(y...);}
	il void write(const char *x){while(*x)pc(*x++);}
}
using namespace FastIO;

const int N=2005,K=55,inf=1e9;

int c,n,k;
string s;
namespace Sub1{
	int typ,bas;
	il bool Check(int len,int opt){
		int tmp=typ;
		for(int i=0;i<min(len,n);i++){
			if((opt&1)<(tmp&1))return 1;
			if((opt&1)>(tmp&1))return 0;
			opt>>=1,tmp>>=1;
		}
		return len<n;
	}
	il void main(){
		typ=0,bas=(1<<n)-1;
		for(int i=0;i<n;i++)typ|=(s[i]-'0')<<i; 
		for(int len=n;len<=15;len++){
			int lim=1<<len;
			for(int S=0;S<lim;S++){
				bool fl=0;
				for(int p=n;p<=len;p++)
					if(((S>>(p-n)&bas))==typ){fl=1;break;}
				if(!fl)continue;
				int cnt=0;
				for(int l=0;l<len;l++)for(int r=l;r<len;r++)
					cnt+=Check(r-l+1,S>>l&((1<<(r-l+1))-1));
				if(cnt==k){
					for(int i=0;i<len;i++)pc((S>>i&1)|48);
					return pc('\n');
				}
			}
		}
		write("Impossible\n");
	}
}
namespace Sub2{
	int m,wgt[N],dp[N],_dp[N];
	il void main(){
		if(n==1)return write("Impossible\n");
		for(m=1;;m++){
			if(m<n)wgt[m]=m*(m+1)/2;
			else wgt[m]=(n-1)*(m+m-n+2)/2;
			if(wgt[m]>k)break;
		}
		if(m<=n)return write("Impossible\n");
		for(int t=0;t<=k;t++)dp[t]=inf;
		dp[0]=0;
		for(int i=1;i<m;i++)
			for(int t=0;t<=k-wgt[i];t++){
				if(dp[t]==inf)continue;
				int _t=t+wgt[i];
				if(dp[_t]>dp[t]+1+i){
					_dp[_t]=i;
					dp[_t]=dp[t]+1+i;
				}
			}
		if(dp[k]==inf)return write("Impossible\n");
		for(int t=k;t>0;){
			int len=_dp[t];t-=wgt[len];
			for(int i=1;i<=len;i++)pc(48);
			if(t)pc(49);
		}
		pc('\n');
	}
}
namespace Sub3{
	bitset<N>dp[N][K][2];
	int _dp[N][K][2][N];
	il int Calc(int c,int p,int o,int t){
		int ret=t;ret+=o*(k+1);
		ret+=p*2*(k+1);
		ret+=c*(n+1)*2*(k+1);
		return ret;
	}
	il void Show(int len,int p,int o,int t){
		if(len==0)return ;
		int typ=_dp[len][p][o][t];
		int bas,_c,_p,_o,_t;
		bas=(n+1)*2*(k+1),_c=typ/bas,typ%=bas;
		bas=2*(k+1),_p=typ/bas,typ%=bas;
		bas=k+1,_o=typ/bas,typ%=bas,_t=typ; 
		pc(_c|48),Show(len-1,_p,_o,_t);
	}
	il void main(){
		for(int p=0;p<=n;p++)for(int o:{0,1})
			for(int t=0;t<=k;t++)dp[0][p][o][t]=0;
		dp[0][0][0][0]=1;
		for(int len=1;len<=k;len++){
			for(int p=0;p<=n;p++)for(int o:{0,1})
				for(int t=0;t<=k;t++)dp[len][p][o][t]=0;
			for(int p=0;p<=n;p++)for(int o:{0,1})
				for(int t=0;t<=k;t++){
					if(!dp[len-1][p][o][t])continue;
					int p0=0,o0=o,t0=t+len;
					if(t0<=k){
						dp[len][p0][o0][t0]=1;
						_dp[len][p0][o0][t0]=Calc(0,p,o,t);
					}
					int p1=p+1,o1=o,t1=t;
					if(p1<n)t1+=len;
					else p1=n,o1=1,t1+=n-1;
					if(t1<=k){
						dp[len][p1][o1][t1]=1;
						_dp[len][p1][o1][t1]=Calc(1,p,o,t);
					}
				}
			for(int p=0;p<=n;p++)if(dp[len][p][1][k])
				return Show(len,p,1,k),pc('\n');
		}
		write("Impossible\n");
	}
}
il void Run(){
	read(n,k,s);
	if(1<=c&&c<=3)Sub1::main();
	if(4<=c&&c<=6)Sub2::main();
	if(7<=c&&c<=9)Sub3::main();
}

int T;
il void main(){
	freopen("string.in" ,"r",stdin );
	freopen("string.out","w",stdout);
	for(read(c,T);T;T--)Run();
}}
int main(){DYC::main(),DYC::flush();}

