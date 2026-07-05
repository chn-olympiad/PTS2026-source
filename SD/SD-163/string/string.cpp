#include<bits/stdc++.h>
#define cmin(a,b) a=std::min(a,b)
#define cmax(a,b) a=std::max(a,b)
#define inf
#define mod
#define maxn 205
#define maxk 3005
#define int long long
#define pii std::pair<int,int>
#define pb push_back
#define fi first
#define se second
int C,T,n,K;
char s[maxn];
namespace Sub1{
	int m;
	char t[maxn];
	bool cmp(int l,int r){
		for(int i=1;i<=r-l+1;i++){
			if(t[l+i-1]!=s[i]){
				return t[l+i-1]<s[i];
			}
		}
		return r-l+1<n;
	}
	int calc(){
		int res=0;
		for(int l=1;l<=m;l++) for(int r=l;r<=m;r++){
			res+=cmp(l,r);
		}
		return res;
	}
	bool chk(){
		for(int l=1;l+n-1<=m;l++){
			int flag=1;
			for(int i=1;i<=n;i++){
				if(s[i]!=t[l+i-1]) flag=0;
			}
			if(flag) return 1;
		}
		return 0;
	}
	void solve(){
		for(m=n;m<=15;m++){
			for(int i=0;i<(1ll<<m);i++){
				for(int j=1;j<=m;j++) t[j]=((i>>(j-1))&1)+'0';
//				printf("%lld %s %lld\n",m,t+1,calc());
				if(chk()&&calc()==K){
					t[m+1]=0;
					printf("%s\n",t+1);
					return;
				}
			}
		}
		puts("Impossible");
	}
}
namespace Sub2{
	int calc(int len){
		if(len<=n-1) return len*(len+1)/2;
		else return (len+1)*(n-1)-n*(n-1)/2;
	}
	int f[maxk],pre[maxk];
	void _solve(){
		for(int i=n;calc(i)<=K;i++){
			int j=calc(i);
			f[j]=i,pre[j]=0;
		}
		for(int i=1;calc(i)<=K;i++){
			int j=calc(i);
			for(int k=0;k+j<=K;k++){
				if(!f[k]) continue;
				if(!f[k+j]||f[k]+i+1<f[k+j]){
					f[k+j]=f[k]+i+1,pre[k+j]=k;
				}
			}
		} 
		if(!f[K]) return puts("Impossible"),void();
		int x=K;
		while(x){
			int l=f[x]-f[pre[x]]-1;
			while(l--) putchar('0');
			putchar(pre[x]?'1':'0');
			x=pre[x];
		}
		puts("");
	}
	void solve(){
		_solve();
		for(int i=0;i<=K;i++) f[i]=pre[i]=0;
	}
}
namespace Sub3{
	bool f[105][2005][2][2];
	struct node{int i,j,ok;}pre[105][2005][2][2];
	void update(int i,int j,int l,int ok,int _i,int _j,int _ok){
		if(f[i][j][l][ok]) return;
		f[i][j][l][ok]=1;
		pre[i][j][l][ok]={_i,_j,_ok};
	}
	void output(int i,int j,int l,int ok){
		while(i){
//			std::cerr<<i<<' '<<j<<' '<<l<<' '<<ok<<'\n';
			node e=pre[i][j][l][ok];
			int len=i-e.i;
			while(len--) putchar(l+'0');
			l^=1,i=e.i,j=e.j,ok=e.ok;
		}
		puts("");
//		std::cerr<<i<<' '<<j<<' '<<l<<' '<<ok<<'\n';
//		std::cerr<<".\n";
	}
	void _solve(){
		f[0][0][0][0]=f[0][0][1][0]=1;
		for(int i=0;i<=100;i++) for(int j=0;j<=K;j++){
			// f[i][j][1][ok]
			for(int ok:{0,1}){
				if(!f[i][j][1][ok]) continue;
				for(int len=1;i+len<=100;len++){
					int cnt=(2*i+len+1)*len/2;
					if(j+cnt>K) continue;
					update(i+len,j+cnt,0,ok,i,j,ok);
				} 
			}
			// f[i][j][0][ok]
			for(int ok:{0,1}){
				if(!f[i][j][0][ok]) continue;
				for(int len=1;i+len<=100;len++){
					int cnt=0;
					if(len<=n-1) cnt=len*(len+1)/2;
					else cnt=(len-(n-1))*(n-1)+(n-1)*n/2;
					cnt+=std::min(len,n-1)*i;
					if(j+cnt>K) continue;
					update(i+len,j+cnt,1,ok|(len>=n),i,j,ok);
				}
			}
		}
		for(int i=n;i<=100;i++) for(int lst:{0,1}){
			if(f[i][K][lst][1]){
				output(i,K,lst,1);
				return;
			}
		}
		puts("Impossible");
	}
	void solve(){
		_solve();
		for(int i=0;i<=100;i++) for(int j=0;j<=K;j++){
			for(int l:{0,1}) for(int ok:{0,1}){
				f[i][j][l][ok]=0;
				pre[i][j][l][ok]={0,0,0};
			}
		}
	}
}
namespace Sub4{
	int P1,P2;
	bool f[105][2005][3][2];
	struct node{int i,j,l,ok;}pre[105][2005][3][2];
	void update(int i,int j,int l,int ok,int _i,int _j,int _l,int _ok){
		if(f[i][j][l][ok]) return;
		f[i][j][l][ok]=1;
		pre[i][j][l][ok]={_i,_j,_l,_ok};
	}
	void output(int i,int j,int l,int ok){
		while(i){
			node e=pre[i][j][l][ok];
			int len=i-e.i;
			while(len--) putchar(std::min(1ll,l)+'0');
			l=e.l,i=e.i,j=e.j,ok=e.ok;
		}
		puts("");
	}
	void _solve(){
		for(int i=1;i<=n;i++){
			if(s[i]=='0') P1=i;
		}
		P2=n-P1;
		f[0][0][0][0]=f[0][0][1][0]=1;
		for(int i=0;i<=100;i++) for(int j=0;j<=K;j++){
			// f[i][j][2][ok]
			for(int ok:{0,1}){
				if(!f[i][j][2][ok]) continue;
				for(int len=1;i+len<=100;len++){
					int cnt=0,l1=std::min(len,P1-1);
					cnt+=l1*(l1+1)/2;
					if(len>=P1) cnt+=n-1;
					if(len>P1){
						cnt+=(P1+1+len)*(len-P1)/2+i*(len-P1);
					}
					if(j+cnt>K) continue;
					update(i+len,j+cnt,0,ok|(len>=P1),i,j,2,ok);
				} 
			}
			// f[i][j][1][ok]
			for(int ok:{0,1}){
				if(!f[i][j][1][ok]) continue;
				for(int len=1;i+len<=100;len++){
					int cnt=0,l1=std::min(len,P1-1);
					cnt+=l1*(l1+1)/2;
					if(len>=P1) cnt+=i+P1;
					if(len>P1){
						cnt+=(P1+1+len)*(len-P1)/2+i*(len-P1);
					}
					if(j+cnt>K) continue;
					update(i+len,j+cnt,0,ok,i,j,1,ok);
				} 
			}
			// f[i][j][0][ok]
			for(int ok:{0,1}){
				if(!f[i][j][0][ok]) continue;
				for(int len=1;i+len<=100;len++){
					update(i+len,j,1+(len>=P2),ok,i,j,0,ok);
				}
			}
		}
		for(int i=n;i<=100;i++) for(int lst:{0,1,2}){
			if(f[i][K][lst][1]){
				output(i,K,lst,1);
				return;
			}
		}
		puts("Impossible");
	}
	void solve(){
		_solve();
		for(int i=0;i<=100;i++) for(int j=0;j<=K;j++){
			for(int l:{0,1,2}) for(int ok:{0,1}){
				f[i][j][l][ok]=0;
				pre[i][j][l][ok]={0,0,0};
			}
		}
	}
}
signed main(){
	freopen("string.in","r",stdin); 
	freopen("string.out","w",stdout); 
	scanf("%lld%lld",&C,&T);
	while(T--){
		scanf("%lld%lld",&n,&K);
		scanf("%s",s+1);
		if(C<=3) Sub1::solve();
		else if(C<=6) Sub2::solve();
		else if(C<=9) Sub3::solve();
		else if(C<=12) Sub4::solve();
	} 
	return 0;
}
/*
12:06 Sub 1~6
12:46 Sub 1~9
13:20 Sub 1~12
*/

