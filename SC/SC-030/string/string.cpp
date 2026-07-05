#include<bits/stdc++.h>

//#define DBG

#ifdef DBG
#define dbg(...) fprintf(stderr,__VA_ARGS__)
#else
#define dbg(...) void()
#endif

#define il inline __attribute((always_inline))

using u32=unsigned int;
using i64=long long;
using u64=unsigned long long;

template<typename T=int>
il T read(){
	T x=0;char c=getchar(),f=0;
	while(c<'0'||'9'<c) f=(c=='-'),c=getchar();
	while('0'<=c&&c<='9') x=x*10+(c&15),c=getchar();
	return f?-x:x;
}

template<typename T>
void print(T x){
	if(x<0) putchar('-'),x=-x;
	if(x>=10) print(x/10),x%=10;
	putchar(x|'0');
}

using sstr=std::basic_string<char>;

int subid;

const int INF=0x3f3f3f3f;
const int N=210;
const int CK=3010;

char s[N];

int n,K;

sstr S,now,res;

int LIM;

void dfs(int p,int val,char flg){
	if(p>LIM||val>K) return;
	if(p>=res.size()&&!res.empty()) return;
	if(flg&&val==K){
		res=now;
		return;
	}
	int i,j,o;
	for(int o=0;o<2;++o){
		int nv=val;
		char nf=flg;
		now+=o;
		sstr chk;
		for(j=p;~j;--j) chk+=now[j],nv+=(chk<S),nf|=(chk==S);
		dfs(p+1,nv,nf);
		now.pop_back();
	}
} 	

void solve1(){
	if(1<=subid&&subid<=3) LIM=15;
	else LIM=510;
	dfs(0,0,0);
	if(!res.empty()) std::reverse(res.begin(),res.end());
}


void solveB(){
	
	static int dp[CK][2],fr[CK][2],val[CK];
	memset(dp,0x3f,sizeof(dp));
	memset(val,0x3f,sizeof(val));
	
	
	int i,j,now=0,a,b;
	for(i=1;;++i){
		now+=std::min(i,n-1);
		if(now>K) break;
		val[now]=i;
	}
	
	dp[0][0]=0;
//	for(i=1;i<=K;++i) for(j=1;j<i;++j) for(a=0;a<2;++a) for(b=0;b<2;++b) dpB[i][a|b]=std::min(dpB[i][a|b],dpB[j][a]+dpB[i-j][b]);
	
	for(i=0;i<=K;++i) for(j=1;i+j<=K;++j) for(a=0;a<2;++a){
		b=a|(n<=val[j]);
		if(dp[i][a]+val[j]+1<dp[i+j][b]) dp[i+j][b]=dp[i][a]+val[j]+1,fr[i+j][b]=a?j:-j;
	}
	
//	dbg("%d\n",dp[K][1]);
	
	if(dp[K][1]!=INF){
		i=K,a=1;
		while(i){
			j=fr[i][a];
			if(j>0) a=1;
			else a=0,j=-j;
			for(b=0;b<val[j];++b) res+=char(0);
			if(i-=j) res+=char(1);
		}
		
	}
	
}

void solveC(){
	const int N=500;
	static int dp[N+10][3010][2];
	int i,j,a,b,p,q,na,nb;
	memset(dp,0,sizeof(dp));
	dp[0][0][0]=-1;
	
	std::vector<std::array<int,5>> ends;
	
	for(i=0;i<=N;++i){ 
		for(j=0;j<K;++j) for(p=0;p<2;++p)if(dp[i][j][p]){
			na=j;
			for(a=0;i+a<=N;){
				nb=na;
				q=p|(a>=n);
				
				if(nb==K&&q){
					ends.push_back({i+a,a,0,j,p});
					break;
				}
				
				for(b=1;i+a+b<=N;++b){
					nb+=i+a+b;
					if(nb>K) break;
					if(nb==K&&q){
						ends.push_back({i+a+b,a,b,j,p});
						break;
					}
					dp[i+a+b][nb][q]=b+a*N+j*N*N+p*N*N*K;
				}
				++a;
				if(a<n) na+=i+a;
				else na+=n-1;
				if(na>K) break;
			}
		}
	} 
	
	if(ends.empty()) return;
	
	std::sort(ends.begin(),ends.end());
	
	{
		auto [i,a,b,j,p]=ends[0];
//		dbg("%d %d %d\n",i,a,b);
		while(1){
//			dbg("i:%d a:%d b:%d %d ->",i,a,b,j);
			i-=a+b;
			
			
			while(b--) res+=char(0);
			while(a--) res+=char(1);
			
			if(!i) break;
			
			int v=dp[i][j][p];
//			assert(v);
			b=v%N,v/=N;
			a=v%N,v/=N;
			j=v%K,v/=K;
			
			p=v;
		}
//		std::reverse(res.begin(),res.end());
//		dbg("!%d %d\n",res.size(),j);
	}
	
//	print(i),putchar('\n');
}

void solve(){
	res.clear();
	S.clear();
	
	int i,j;
	n=read();
	K=read();
	
	scanf("%s",s);
	for(i=0;i<n;++i) S+=s[i]&1;
	
	if(n==1&&S[0]==0) return printf("Impossible\n"),void();
	
	if(4<=subid&&subid<=6) solveB();
	else if(7<=subid&&subid<=9) solveC();
	else solve1();
	
//	dbg("!!%d\n",res.size());
	if(res.empty()) printf("Impossible");
	else for(auto c:res) putchar(c|'0');
	putchar('\n');
	
//	if(!res.empty()){
//		for(i=0;i<res.size();++i){
//			sstr now;
//			for(j=i;j<res.size();++j) now+=res[j],K-=(now<S);
//		}
////		dbg("!!!%d\n",K);
//		assert(K==0);
//	}
}

int main(){
#ifndef ZIGAO
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
#endif
	
	subid=read();
	int T=read();
	while(T--) solve();
	
	return 0;
}