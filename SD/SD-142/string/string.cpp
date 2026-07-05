#include<bits/stdc++.h>
typedef long long ll;
inline void rd(){}
template<typename T,typename ...U>
inline void rd(T &x,U &...args){
	T f=1;x=0;int ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')x=x*10+(ch-48),ch=getchar();
	x*=f;rd(args...);
}
const int N=205,M=3005;
int c,T,n,k;
char s[N];
namespace Sub3{
	const int N=55,M=2005;
	int lcp[2];
	std::bitset<M> b[M<<1][N][2];
	void Get(int i,int j,int t,int k){
		if(!i)return ;
		for(int jt=0;jt<=n;jt++)for(int tt:{0,1})for(int op:{0,1}){
			int nj=std::min(lcp[tt],jt+1);
			int v=(nj==n?n-1:(s[nj+1]=='1'?i:nj));
			if(nj==j&&(op|(nj==n))==t){
				if(k>=v&&b[i-1][jt][op][k-v]){
					putchar(tt+'0');
					Get(i-1,jt,op,k-v);
					return ;
				}
			}
		}
	}
	inline void Solve(){
		for(int i=0;i<=2*k;i++)
			for(int j=0;j<=n;j++)for(int t:{0,1})b[i][j][t].reset();
		lcp[0]=lcp[1]=0;
		for(int i=1;i<=n;i++){
			if(i==1?s[i]!='0':s[i]!=s[i-1])break;
			lcp[0]=i;
		}
		for(int i=1;i<=n;i++){
			if(i==1?s[i]!='1':s[i]!=s[i-1])break;
			lcp[1]=i;
		}
		b[0][0][0]=1;
		int aa=0,ab=0,ac=0;
		for(int i=0;i<=2*k;i++){
			int flag=0;
			for(int j=0;j<=n;j++)for(int t:{0,1})for(int op:{0,1}){
				int nj=std::min(lcp[t],j+1);
				int v=(nj==n?n-1:(s[nj+1]=='1'?i+1:nj));
				int nop=(op|(nj==n));
				b[i+1][nj][nop]|=(b[i][j][op]<<v);
				if(nop&&b[i+1][nj][nop][k]){
					aa=i+1;
					ab=nj;
					ac=op;
					flag=1;
				}
			}
			if(flag)break;
		}
		if(!aa){
			puts("Impossible");
			return ;
		}
		Get(aa,ab,ac,k);
		putchar('\n');
	}
}
namespace Sub2{
	const int M=2005,INF=1e9;
	int f[M],pr[M],cnt,bas;
	inline void Get(int v){
		if(v==bas)return ;
		int k=f[v]-f[pr[v]];
		if(k==1)++cnt;
		else{
			for(int i=1;i<k;i++)putchar('0');
			putchar('1');
		}
		Get(pr[v]);
	}
	inline void Solve(){
		if(n==1){
			puts("Impossible");
			return ;
		}
		bas=n*(n+1)/2-1;
		if(bas>k){
			puts("Impossible");
			return ;
		}
		for(int i=0;i<=k;i++)f[i]=INF;
		f[bas]=0;
		auto Go=[&](int i,int j,int v){
			if(j>k)return ;
			if(f[j]>f[i]+v){
				f[j]=f[i]+v;
				pr[j]=i;
			}	
		};
		for(int i=bas;i<=k;i++){
			Go(i,i+n-1,1);
			for(int j=1,now=1;j<=n-1;++j,now+=j){
				Go(i,i+now,j+1);
			}
		}
		cnt=n;
		if(f[k]>=INF){
			puts("Impossible");
			return ;
		}
		Get(k);
		for(int i=1;i<=cnt;i++)putchar('0');
		putchar('\n');
	}
}
namespace Sub1{
	inline void Solve(){
		int now=0,flag=0;
		for(int i=n;i>=1;i--)now=now*2+(s[i]-'0');
		for(int len=n;len<=15;len++){
			int res=-1;
			for(int t=0;t<(1<<len);t++){
				int flag=0;
				for(int i=0;i+n<=len;i++){
					if((t>>i&now)==now)flag=1;
				}
				if(!flag)continue;
				int cnt=0;
				for(int i=0;i<len;i++){
					for(int j=i;j<len;j++){
						if((now>>(j-i)&1)>(t>>j&1)){
							cnt+=(len-j);
							break;
						}
						if((j-i+1)>=n||((now>>(j-i)&1)<(t>>j&1)))break;
						cnt++;
					}
				}
				if(cnt==k){
					res=t;
					break;
				}
			}
			if(res!=-1){
				flag=1;
				for(int i=0;i<len;i++)printf("%d",(res>>i&1));
				printf("\n");
				break;
			}
		}
		if(!flag){
			puts("Impossible");
		}
	}
}
inline void Solve(){
	rd(n,k);
	scanf("%s",s+1);
	int flagB=1,flagC=1;
	for(int i=1;i<=n;i++)flagB&=(s[i]=='0');
	for(int i=1;i<=n;i++)flagC&=(s[i]=='1');
	if(flagC)Sub3::Solve();
	else if(flagB)Sub2::Solve();
	else Sub1::Solve();
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	rd(c,T);
	while(T--)Solve();
	return 0;
}
