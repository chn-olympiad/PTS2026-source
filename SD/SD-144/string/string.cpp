#include<bits/stdc++.h>
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;
typedef unsigned __int128 ulll;
typedef double db;
typedef long double ld;
#define fir first
#define sec second
#define pb push_back
#define ppc __builtin_popcountll
using namespace std;
void rd(){}
template<typename T,typename ...U> void rd(T &x,U &...arg){
	x=0;int f=1,c=getchar();
	while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9') x=x*10+c-48,c=getchar();
	x*=f;rd(arg...);
}
void rds(char *s){
	int c=getchar();
	while(c<33||c>126) c=getchar();
	while(c>=33&&c<=126) *s=char(c),s++,c=getchar();
	*s='\0'; 
}

/*
猜测在串后面加的字符不多 至多15个 可以暴力枚举
在前面贪心地加入0 直到再加入4个就会超
然后枚举前面长度<=8的字符串进行check
*/

int brute_check(string t,string s){
	int ln=int(t.length()),res=0;
	bool valid=0;
	for(int l=0;l<ln;l++){
		for(int r=l;r<ln;r++){
			if(t.substr(l,r-l+1)<s){
				res++;
			}
			if(t.substr(l,r-l+1)==s){
				valid=1;
			}
		}
	}
	if(valid) cerr<<"ok\n";
	else cerr<<"WA\n";
	return res;
}

inline ull at(ull s,int i){return (s>>i)&1;}

const string IMP="Impossible";
const int maxn=10005,D=3000;

int testid,N,K;
char s[maxn];

const int P1=998244353,P2=1e9+7,BASE=331;
ll pw1[maxn],pw2[maxn];
ll h1[maxn],h2[maxn];
inline ll geth1(int l,int r){
	ll t=h1[l]-h1[r+1]*pw1[r-l+1]%P1;
	return t<0?t+P1:t;
}
inline ll geth2(int l,int r){
	ll t=h2[l]-h2[r+1]*pw2[r-l+1]%P2;
	return t<0?t+P2:t;
}
inline ull geth(int l,int r){return geth1(l,r)<<32|geth2(l,r);}

inline int lcp(int x,int y,int lim){
	int l=0,r=lim;
	while(l<=r){
		int mid=(l+r)>>1;
		if(geth(x,x+mid-1)==geth(y,y+mid-1)) l=mid+1;
		else r=mid-1;
	}
	return r;
}

int val[maxn];

void __main(){
	rd(N,K);
	rds(s);

	if(N==1&&s[0]=='0'){
		cout<<IMP<<"\n";
		return; 
	}

	string s0(s,s+N);
	auto K0=brute_check(s0,s0);
	if(K0>K){
		cout<<IMP<<"\n";
		return;
	}

	bool all0=accumulate(s,s+N,0)==48*N;

	for(int i=N-1;~i;i--) s[i+D]=s[i];

	const int inf=5000;
	const int B=24;
	string ans(inf,'0');
	for(int x=0;x<=18;x++){
		if(x+N>=int(ans.length())) break;
		for(int mask=0;mask<(1<<x);mask++){
			for(int i=0;i<x;i++) s[N+i+D]=at(mask,i)?'1':'0';
			h1[N+x+1+D]=h2[N+x+1+D]=0;
			for(int i=N+x-1;~i;i--){
				h1[i+D]=(h1[i+D+1]*BASE+s[i+D])%P1;
				h2[i+D]=(h2[i+D+1]*BASE+s[i+D])%P2;
			}
			int now=0;
			auto calc=[&](int p){
				int lim=min(N+x-p,N);
				int ln=lcp(p+D,D,lim);
				int cur=0;
				if(ln==lim){
					cur=min(N-1,lim);
				}
				else{
					char c1=s[ln+D],c2=s[p+ln+D];
					if(c1<c2) cur=ln;
					else cur=N+x-p;
				}
				return cur;
			};
			for(int i=0;i<N+x;i++){
				val[i+D]=calc(i);
				now+=val[i+D];
			}
			if(now>K) continue;
//			cerr<<"now0 = "<<now<<"\n";
			int p=-1;
			while(1){
				s[p+D]='0';
				h1[p+D]=(h1[p+D+1]*BASE+s[p+D])%P1;
				h2[p+D]=(h2[p+D+1]*BASE+s[p+D])%P2;
				val[p+D]=all0?N-1:N+x-p;
//				if(p<-N-1){
//					val[p+D]=val[p+1+D];
//					if(val[p+1+D]==N+x-(p+1)) val[p+D]++;
////					auto t=calc(p);
////					if(val[p+D]!=t){
////						cerr<<val[p+D]<<" "<<t<<"\n";
////						exit(0);
////					}
//				}
//				else{
//					val[p+D]=calc(p);
//				}
//				val[p+D]=calc(p);
//				if(val[p+D]!=calc(p)){
//					cerr<<val[p+D]<<" "<<N+x-p<<"\n";
//					exit(0);
//				}
				if(now+val[p+D]<K){
					now+=val[p+D];
					p--;
				}
				else{
					break;
				}
			}
//			cerr<<"\n";
			int res=min(18,B-x);
			p=min(-1,p+res/2);
			now=0;
			for(int i=p+1;i<N+x;i++) now+=val[i+D];
//			cerr<<"now1 = "<<now<<", p = ";
			for(int y=0;y<=res;y++){
				for(int mask=0;mask<(1<<y);mask++){
					if(x+abs(p+1)+y+N>=int(ans.length())) break;
					int cur=0;
					for(int i=0;i<y;i++){
						s[p-i+D]=at(mask,i)?'1':'0';
						h1[p-i+D]=(h1[p-i+D+1]*BASE+s[p-i+D])%P1;
						h2[p-i+D]=(h2[p-i+D+1]*BASE+s[p-i+D])%P2;
						cur+=calc(p-i);
					}
					if(now+cur==K){
						ans=string(s+p+1-y+D,s+N+x+D);
//						assert(int(ans.length())==x+abs(p+1)+y+N);
					}
				}
			}
		}
	}

	if(ans.length()==inf){
		cout<<IMP<<"\n";
		cerr<<"maybe wrong\n";
		cerr<<N<<" "<<K<<"\n";
		cerr<<s0<<"\n";
	}
	else{
		cout<<ans<<"\n";
//		auto real_K=brute_check(ans,string(s+D,s+N+D));
//		cerr<<"real_K = "<<real_K<<", expect = "<<K<<"\n";
	}
}

int main(){
//	freopen("1.in","r",stdin);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	freopen("1.out","w",stdout);

	pw1[0]=pw2[0]=1;
	for(int i=1;i<maxn;i++) pw1[i]=pw1[i-1]*BASE%P1,pw2[i]=pw2[i-1]*BASE%P2;

	int T;
	rd(testid,T);
	while(T--) __main();
//	string s,t;
//	cin>>s>>t;
//	cerr<<brute_check(t,s)<<"\n";
	return 0;
}
