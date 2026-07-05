#include <bits/stdc++.h>
#define pii pair<int,int>
#define pb emplace_back
#define mk make_pair
#define ll long long
#define se second
#define fi first
#ifdef int
#define inf (int)(1e18+10)
#else
#define inf (int)(1e9+10)
#endif
using namespace std;
const int Max=2e5+10;
const int mod=998244353;
const double eps=1e-9;

int read(){
	int res=0,v=1;char c=getchar();
	while(c<'0'||c>'9'){v=(c=='-'?-1:1);c=getchar();}
	while(c>='0'&&c<='9'){res=(res<<1)+(res<<3)+(c^48);c=getchar();}
	return res*v;
}

int n,k;char c[Max];

namespace Baoli{
	char t[Max];int lent,lens;
	bool chk(int k){
		int res=0;
		if(lent<lens)return 0;
		for(int i=1;i<=lent;++i){
			int flag=1;
			for(int j=1;j<=lens;++j){
				if(c[j]!=t[i+j-1])flag=0;
			}
			res|=flag;
		}
		if(!res)return 0;
		for(int i=1;i<=lent;++i){
			for(int j=1;j<=lens&&i+j-1<=lent;++j){
				if(c[j]<t[i+j-1])break;
				if(c[j]>t[i+j-1]){
					k-=lent-(i+j-1)+1;
					break;
				}
				if(c[j]==t[i+j-1]&&j!=lens)--k;
			}
		}
		if(k)return 0;
		return 1;
	}
	
	void Get(int x,int z){
		for(int i=0;i<z;++i){
			t[i+1]=((x>>i)&1)+'0';
		}
	}
	
	void work(){
		lens=strlen(c+1);
		for(int i=1;i<=15;++i){
			lent=i;
			for(int j=0;j<(1<<i);++j){
				Get(j,i);
				if(chk(k)){
					for(int i=1;i<=lent;++i)cout << t[i];
					cout << '\n';
					return;
				}
			}
		}
		cout << "Impossible\n";
	}
	
	
}

namespace SubB{
	
	int sum[Max];
	
	int GetAns(int k){
		int ans=0;
		for(int i=n-1;i>=1;--i){
			int x=k/sum[i];
			k-=sum[i]*x;
			ans+=x*(i+1);
		}
		return ans;
	}
	
	void work(){
		int m=strlen(c+1);
		int Ans=inf,pos=0;
		int n=m;
		for(int i=1;i<m;++i){
			sum[i]=i*(i+1)/2;
		}
		while(1){
			int res=(n-m+1)*(m-1)+m*(m-1)/2;
			if(res>k)break;
			int RR=GetAns(k-res)+n;
			if(RR<Ans){Ans=RR;pos=n;}
			++n;
		}
		if(!pos){cout << "Impossible\n";return;}
		n=pos;
		for(int i=1;i<=n;++i)cout << 0;
		int res=(n-m+1)*(m-1)+(m)*(m-1)/2;
		k-=res;
		for(int i=m-1;i>=1;--i){
			while(k>=sum[i]){
				cout << 1;
				for(int j=1;j<=i;++j)cout << 0;
				k-=sum[i];
			}
		}
		cout << '\n';
		
	}
	
}

namespace SubC{
	
	void work(){
		int m=strlen(c+1);
		int n=m;
		while(n<=5000){
			int z=(n*(n+1))/2;
			if(z>=k){
				int R=z-k;
				int r=n-R+1;
				int l=r-m+1;
				if(l>0&&r<=n){
					for(int i=1;i<l;++i)cout << 0;
					for(int i=l;i<=r;++i)cout<< 1;
					for(int i=r+1;i<=n;++i)cout<< 0;
					cout << "\n";return;
				}
			}
			++n;
		}
		cout << "Impossible\n";
	}
}

int C,T;

void work(){
	n=read(),k=read();scanf("%s",c+1);
	int a1=0,a2=0;
	for(int i=1;i<=n;++i){
		if(c[i]=='0')++a1;
		if(c[i]=='1')++a2;
	}
	if(C<=3)Baoli::work();
	if(C>=4&&C<=6)SubB::work();
	if(C>=7&&C<=9)SubC::work();
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	C=read();T=read();
//	C=10;T=1;
	while(T--)work();
	
	
	return 0;
};