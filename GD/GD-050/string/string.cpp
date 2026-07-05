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

template<typename I>void chkmn(I &x,I y){
	x=min(x,y);
	return;
}
template<typename I>void chkmx(I &x,I y){
	x=max(x,y);
	return;
}

int Tid;

const int N=205,M=3005,inf=1e9;

int n,k;
bool a[N];

namespace subA{
	bool s[N],ck;
	int sm[N],now;
	void dg(int x){
		if(x>now){
			bool pd=0;
			int w=0;
			fr(i,1,now){
				sm[i]=0;
				while(sm[i]+1<=n&&i+sm[i]<=now&&a[sm[i]+1]==s[i+sm[i]])sm[i]++;
				if(sm[i]==n)pd=1,w+=n-1;
				else if(a[sm[i]+1]<s[i+sm[i]])w+=sm[i];
				else w+=(now-i+1);
			}
			if(!pd)return;
			if(w==k)ck=1;
			return;
		}
		s[x]=1;
		dg(x+1);
		if(ck)return;
		s[x]=0;
		dg(x+1);
		return;
	}
	void Solve(){
		ck=0;
		fr(i,n,15){
			now=i;
			dg(1);
			if(ck)break;
		}
		if(!ck){
			printf("Impossible\n");
			return;
		}
		fr(i,1,now){
			if(s[i])putc('1');
			else putc('0');
		}
		putc('\n');
		return;
	}
}

namespace subB{
	int dp[M][N];
	bool s[M];int s1;
	void Solve(){
		k-=(n*(n+1)/2-1);
		if(k<0){
			printf("Impossible\n");
			return;
		}
		fr(i,0,k)fr(j,0,n-1){
			dp[i][j]=inf;
		}
		dp[0][n-1]=n;
		fr(i,0,k){
			fr(j,1,n-1){
				if(dp[i][j]==inf)continue;
				chkmn(dp[i][1],dp[i][j]+1);
			}
			fr(j,1,n-1){
				if(dp[i][j]==inf)continue;
				if(i+j<=k)chkmn(dp[i+j][min(j+1,n-1)],dp[i][j]+1);
			}
		}
		int i=k,j=1;
		fr(p,1,n-1){
			if(dp[i][p]<dp[i][j])j=p;
		}
		s1=0;
		while(i!=0||j!=n-1){
			if(j==1){
				fr(p,1,n-1){
					if(dp[i][p]+1==dp[i][j]){
						s[++s1]=1;
						j=p;break;
					}
				}
				if(j!=1)continue;
			}
			s[++s1]=0;
			if(i-j+1>=0&&dp[i-j+1][j-1]+1==dp[i][j]){
				i=i-j+1;j=j-1;
			}
			else if(j==n-1&&i-j>=0&&dp[i-j][j]+1==dp[i][j]){
				i=i-j;
			}
		}
		fr(i,1,s1){
			if(s[i])putc('1');
			else putc('0');
		}
		fr(i,1,n){
			putc('0');
		}
		putc('\n');
		return;
	}
}

void Main(){
	
	read(n);read(k);
	fr(i,1,n){
		char ch=gc();
		while(ch!='0'&&ch!='1')ch=gc();
		a[i]=(ch=='1');
	}
	
	if(n==1&&a[1]==0){
		printf("Impossible\n");
		return;
	}
	
	if(Tid<=3)subA::Solve();
	else if(Tid<=6)subB::Solve();
	else subA::Solve();
	
	return;
}

int main(){
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	read(Tid);
	
	int Test=1;
	read(Test);
	while(Test--)Main();
	
	return 0;
}
