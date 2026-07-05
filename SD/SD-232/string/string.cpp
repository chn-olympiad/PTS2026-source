#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
#define IOS ios::sync_with_stdio(false)
#define PY puts("Yes")
#define PN puts("No")
#define PW puts("Impossible")
#define P0 puts("0")
#define P__ puts("")
#define PU puts("--------------------")
#define rep(a,b,c) for(int a=(b);a<=(c);++a)
#define per(a,b,c) for(int a=(b);a>=(c);--a)
#define reprange(a,b,c,d) for(int a=(b);a<=(c);a+=(d))
#define perrange(a,b,c,d) for(int a=(b);a>=(c);a-=(d))
#define graph(i,j,k,l) for(int i=k[j];i;i=l[i].nxt)
#define deb(val) cerr<<#val<<'='<<val<<' '
#define debl(val) cerr<<#val<<'='<<val<<'\n'
#define mp make_pair
#define fi first
#define se second
#define pb emplace_back
#define il inline
#define pc putchar
#define un using namespace
#define popc __builtin_popcountll
#define mem(x,y) memset(x,y,sizeof x)
#define all(x) x.begin(),x.end()
#define lowb lower_bound
#define uppb upper_bound
#define lson(p) ((p)<<1)
#define rson(p) ((p)<<1|1)
#define lowbit(p) ((p)&-(p))
//#define double long double
//#define int long long
//#define int __int128
using namespace std;
using namespace __gnu_pbds;
using pii=pair<int,int>;
using i64=long long;
using u64=unsigned long long;
using i128=__int128;
template<typename T1,typename T2>inline bool ckmx(T1 &x,T2 y){return x>=y?0:(x=y,1);}
template<typename T1,typename T2>inline bool ckmn(T1 &x,T2 y){return x<=y?0:(x=y,1);}
inline auto rd(){
	int _x=0,_f=1;char _ch=getchar();
	while(_ch<'0'||_ch>'9'){if(_ch=='-')_f=-1;_ch=getchar();}
	while(_ch>='0'&&_ch<='9'){_x=(_x<<1)+(_x<<3)+(_ch^48);_ch=getchar();}return _x*_f;
}
template<typename T>inline void write(T _x,char _ch='\n'){
	if(_x<0)putchar('-'),_x=-_x;
	int _y=0;static char _z[40];
	while(_x||!_y)_z[_y++]=_x%10+48,_x/=10;
	while(_y--)putchar(_z[_y]);if(_ch)putchar(_ch);
}
bool Mbg;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
const int mod=998244353;
template<typename T1,typename T2>inline void adder(T1 &x,T2 y){x+=y,(x>=mod)&&(x-=mod);}
template<typename T1,typename T2>inline void suber(T1 &x,T2 y){x-=y,(x<0)&&(x+=mod);}
const int maxn=205,maxk=3e3+5,inf=0x3f3f3f3f,Inf=0x7fffffff;
const i64 llinf=0x3f3f3f3f3f3f3f3f;
int ID;
int n,k;
char str[maxn];
namespace sub1{
	int cmp(int x,int y){
		int wx=__builtin_clz(x),wy=__builtin_clz(y);
		if(wx<wy)y<<=wy-wx;
		if(wx>wy)x<<=wx-wy;
		if(x!=y)return x<y;
		return wx>wy;
	}
	gp_hash_table<int,int>cnt;
	int tot;
	pii arr[maxn];
	void main(){
		int cur=1;
		rep(i,1,n)cur=cur<<1|(str[i]-'0');
		rep(len,n,15){
			rep(S,0,(1<<len)-1){
				cnt.clear();
				rep(i,0,len-1){
					int num=1;
					rep(j,i,len-1){
						num=num<<1|((S>>j)&1);
						cnt[num]++;
					}
				}
				tot=0;
				for(auto i:cnt)arr[++tot]=i;
				sort(arr+1,arr+tot+1,[](pii x,pii y){return cmp(x.fi,y.fi);});
				int sum=0;
				rep(_,1,tot){
					pii i=arr[_];
					if(i.fi==cur){
						if(sum==k){
							rep(p,0,len-1)write((S>>p)&1,0);P__;
							return;
						}else break;
					}
					sum+=i.se;
					if(sum>k)break;
				}
			}
		}
		PW;
	}
}
namespace sub2{
	int f[maxk];
	int g[maxk],pre[maxk];
	void main(){
		if(n==1){
			if(k==0)P0;
			else PW;
			return;
		}
		f[0]=0;
		int p;
		for(p=1;;++p){
			f[p]=f[p-1]+min(n-1,p);
			if(f[p]>k){--p;break;}
		}
		if(p<n)return (void)PW;
		rep(i,0,k)g[i]=inf;
		rep(i,1,p)g[f[i]]=i,pre[f[i]]=i;
		rep(i,1,k)rep(j,1,p)if(f[j]<=i&&ckmn(g[i],g[i-f[j]]+1+j))pre[i]=j;
		vector<int>vec;
		int nw=k;
		while(nw)vec.pb(pre[nw]),nw-=f[pre[nw]];
		reverse(all(vec));
		rep(i,0,(int)vec.size()-1){
			if(i)pc('1');
			rep(_,1,vec[i])pc('0');
		}P__;
	}
}
namespace sub3{
	//len<=70 ´ÓºóÍùÇ° dp 
	bool f[75][maxk][2];
	pii pre[75][maxk][2];
	int dp[maxk];
	const int len=70;
	void main(){
		rep(i,1,k)dp[i]=dp[i-1]+min(i,n-1);
		auto cal=[&](int x){return x*(x+1)/2;};
		rep(i,0,len)rep(j,0,k)rep(o,0,1)f[i][j][o]=0;
		rep(i,n,len)rep(j,0,len-i){
			int res=dp[i]+cal(j)+(n-1)*j;
			if(res<=k)f[i+j][res][1]=1,pre[i+j][res][1]=mp(i,res);
		}
		rep(i,0,len)rep(j,0,k)rep(o,0,1)if(f[i][j][o]){
			if(o){//next is 0
				rep(l,1,len-i){
					int res=cal(l)+l*i;
					if(res+j<=k)f[i+l][res+j][o^1]=1,pre[i+l][res+j][o^1]=mp(l,res);
				}
			}else{//next is 1
				rep(l,n,len-i){
					int res=dp[l]+(n-1)*i;
					if(res+j<=k)f[i+l][res+j][o^1]=1,pre[i+l][res+j][o^1]=mp(l,res);
				}
			}
		}
		int nw=-1,res=k,t;
		rep(i,n,len)rep(o,0,1)if(f[i][k][o]){nw=i,t=o;goto loop;}
	loop:
		if(nw==-1)return (void)PW;
		vector<pii>vec;
		while(res){
			int _nw=pre[nw][res][t].fi,_res=pre[nw][res][t].se;
			if(_res==res){
				vec.pb(t,_nw),vec.pb(t^1,nw-_nw);
			}else{
				vec.pb(t,_nw);
			}
			nw-=_nw,res-=_res,t^=1;
		}
		for(pii i:vec){
			rep(_,1,i.se)pc(i.fi+'0');
		}P__;
	}
}
inline void solve_the_problem(){
	n=rd(),k=rd(),scanf("%s",str+1);
	if(1<=ID&&ID<=3)return sub1::main();
	if(4<=ID&&ID<=6)return sub2::main();
	if(7<=ID&&ID<=9)return sub3::main();
}
bool Med;
signed main(){
	freopen("string.in","r",stdin);freopen("string.out","w",stdout);
//	freopen("string3.in","r",stdin);freopen("out.out","w",stdout);
	fprintf(stderr,"%.3lfMB\n",(&Mbg-&Med)/1048576.0);
	ID=rd();int _=rd();
	rep(__,1,_)solve_the_problem();
}
/*
7 1
7 1997
1111111
-----
4 1
7 2000
0000000
----
1 5
1 1
0
1 1
0
1 1
0
1 1
0
1 1
0
*/

