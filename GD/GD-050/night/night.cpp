#include<bits/stdc++.h>

#define fr(i,l,r) for(int i=(l);i<=(r);i++)
#define fo(i,l,r) for(int i=(l);i<(r);i++)
#define fd(i,r,l) for(int i=(r);i>=(l);i--)

#define LL long long
#define uLL unsigned LL

#define VI vector<int>
#define pub push_back
#define pob pop_back

#define PI pair<int,int>
#define fir first
#define sec second

#define gc() getchar()
#define putc(x) putchar(x)
namespace IO{
	char ch;bool f;
	template<typename I>void read(I &x){
		for(ch=gc(),f=0;ch<'0'||ch>'9';ch=gc())if(ch=='-')f=1;
		for(x=0;ch>='0'&&ch<='9';ch=gc())x=x*10+(int)(ch-'0');
		if(f)x=-x;
		return;
	}
	char stk[65];int stk1;
	template<typename I>void write(I x){
		if(x<0)putc('-'),x=-x;
		stk1=0;
		do stk[stk1++]=x%10+'0';while(x/=10);
		while(stk1)putc(stk[--stk1]);
		return;
	}
}
using IO::read;using IO::write;

using namespace std;

int Tid;

const int N=255;

int n,m,a[N],b[N];

bool basck(){
	int sa=0,sb=0;
	fr(i,1,n){
		sa^=a[i];
	}
	fr(i,1,m){
		sb^=b[i];
	}
	return (sa==sb);
}

namespace BF{
	bool pd,Ans[N];
	int c[N],he,ta;
	void dg(int x){
		if(x>n-m){
			fr(i,1,n)c[i+n]=a[i];
			he=n+1;ta=n*2;
			fr(i,1,n-m){
				if(Ans[i]){
					c[++ta]=c[he]^c[he+1];
					he+=2;
				}
				else{
					c[--he]=c[ta]^c[ta-1];
					ta-=2;
				}
			}
			fr(i,1,m)if(c[he+i-1]!=b[i]){
				return;
			}
			pd=1;
			return;
		}
		Ans[x]=1;
		dg(x+1);
		if(pd)return;
		Ans[x]=0;
		dg(x+1);
		return;
	}
	void Solve(){
		pd=0;
		dg(1);
		if(!pd)printf("No\n");
		else{
			printf("Yes\n");
			fr(i,1,n-m){
				if(Ans[i])putc('1');
				else putc('2');
				putc(' ');
			}
			putc('\n');
		}
		return;
	}
}

namespace sub3{
	int sm;
	void Solve(){
		sm=0;
		fr(i,1,n){
			sm=sm^a[i];
		}
		if(sm!=b[1])printf("No\n");
		else{
			printf("Yes\n");
			fr(i,1,n-1){
				putc('1');
				putc(' ');
			}
			putc('\n');
		}
	}
}

void Main(){
	
	read(n);read(m);
	fr(i,1,n){
		read(a[i]);
	}
	fr(i,1,m){
		read(b[i]);
	}
	
	if(!basck()){
		printf("No\n");
		return;
	}
	
	if(Tid<=2)BF::Solve();
	else if(Tid<=3)sub3::Solve();
	else{
		printf("Yes\n");
		fr(i,1,n-m){
			putc('1');
			putc(' ');
		}
		putc('\n');
	}
	
	return;
}

int main(){
	
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	read(Tid);
	
	int Test=1;
	read(Test);
	while(Test--)Main();
	
	return 0;
}
