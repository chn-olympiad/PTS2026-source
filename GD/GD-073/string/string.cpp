#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std; bool MEM;
using ll=long long; using ld=long double;
using pii=pair<int,int>; using pll=pair<ll,ll>;
const int I=1e9,N=207,K=3007;
const ll J=1e18;
int type,n,k;
char str[N];
namespace solve1 {
	void mian() {
		for (ll t=n;t<=15;t++) {
			for (int s=0;s<1<<t;s++) {
//		for (int t=4;t<=4;t++) {
//			for (int s=10;s<=10;s++) {
				bool flgg=0;
				for (int i=0;i+n<=t;i++) {
					bool flg=1;
					for (int j=0;j<n;j++) if (str[j+1]-'0'!=(s>>i+j&1)) { flg=0; break; }
					if (flg) { flgg=1; break; }
				}
				if (flgg) {
					int res=0;
					for (int l=0;l<t;l++) {
						for (int r=0;r<t-l;r++) {
//							printf("  %d %d %d  %d %d%d\n",l,t-l,n,r,(s>>l+r&1),str[r+1]-'0');
							if ((s>>l+r&1)<str[r+1]-'0') { res+=t-l-r; break; }
							if ((s>>l+r&1)>str[r+1]-'0'||r+1==n) break;
//							cerr<<"     114514\n";
							res++;
						}
//						printf("  %d\n",res);
					}
//					cerr<<res<<"\n";
					if (res==k) {
						for (int i=0;i<t;i++) cout<<(s>>i&1); cout<<"\n";
						return;
					}
				}
			}
		}
		cout<<"Impossible\n";
	}
}
namespace solve2 {
	pii dp[K]; 
	int cal(int x) {
		if (x<n) return x*(x+1)/2;
		else return (n-1)*n/2+(x-n+1)*(n-1);
	}
	void mian() {
		if (n==1) return cout<<"Impossible\n",void();
		memset(dp,60,sizeof(dp));
		for (int i=n;;i++) {
			int w=cal(i);
//			cerr<<i<<" "<<w<<"\n";
			if (w>k) break;
			dp[w]={i,i};
		}
//		cerr<<"1919810\n";
		for (int i=1;i<=k;i++) {
			for (int j=1;;j++) {
				int w=cal(j);
				if (w>=i) break;
				dp[i]=min(dp[i],pii{dp[i-w].fi+j+1,j});
			}
		}
		if (dp[k].fi>=I) cout<<"Impossible\n";
		else {
//			cerr<<"114514\n";
			vector<int> v;
			int x=k; while (x) v.pb(dp[x].se),x-=cal(dp[x].se);
			for (int i=0;i<v.size();i++) {
				if (i) cout<<"1";
				for (int j=0;j<v[i];j++) cout<<"0";
			}
			cout<<"\n";
		}
	}
}
namespace solve3 {
	const int K=2007;
	pii dp[K][K];
	vector<int> ans;
	void chn(pii &x,pii y) { if (y<x) x=y; }
	bool chk(int t) {
		bool flgg=0;
		for (int i=0;i+n<=t;i++) {
			bool flg=1;
			for (int j=0;j<n;j++) if (str[j+1]-'0'!=ans[i+j]) { flg=0; break; }
			if (flg) { flgg=1; break; }
		}
		if (flgg) {
			int res=0;
			for (int l=0;l<t;l++) {
				for (int r=0;r<t-l;r++) {
					if (ans[l+r]<str[r+1]-'0') { res+=t-l-r; break; }
					if (ans[l+r]>str[r+1]-'0'||r+1==n) break;
					res++;
				}
			}
			if (res==k) return 1;
		}
		return 0;
	}
	void mian() {
		memset(dp,60,sizeof(dp));
		for (int i=n-1;;i++) {
			int w=i*(i+1)/2+n-1;
			if (w>k) break;
			dp[w][0]={i+1,-1};
		}
//		for (int i=0;i<=k;i++,printf("\n")) for (int j=0;j*(j+1)/2<=k;j++) printf(" %d",dp[i][j].fi); printf("\n");
		for (int i=n;i<=k;i++) {
			if (i+(n-1)<=k) {
				chn(dp[i+(n-1)][0],pii{dp[i][0].fi+1,1});
				for (int j=n;j*(j+1)/2<=k;j++) chn(dp[i+(n-1)][0],pii{dp[i][j].fi+1,1});
			}
			for (int j=0;j*(j+1)/2<=k;j++) {
				int w=i+dp[i][j].fi+1;
				if (w<=k) chn(dp[w][j],pii{dp[i][j].fi+1,0});
			}
		}
//		for (int i=0;i<=k;i++,printf("\n")) for (int j=0;j*(j+1)/2<=k;j++) printf(" %d",dp[i][j].fi); printf("\n");
		pii mnn={I,0};
		for (int j=0;j*(j+1)/2<=k;j++) mnn=min(mnn,pii{dp[k][j].fi,j});
		if (mnn.fi<I) {
			ans.clear();
			int i=k,j=mnn.se,lst=0;
			while (1) {
				if (dp[i][j].se==-1) {
					for (int l=1;l<=n;l++) ans.pb(1);
					for (int l=1;l<=dp[i][j].fi-n;l++) ans.pb(0);
					break;
				}
				else {
					if (dp[i][j].se==1) lst=max(lst,n);
					ans.pb(max(dp[i][j].se,min(lst,1))),i-=dp[i][j].se?n-1:dp[i][j].fi;
					lst=max(lst-1,0);
				}
			}
			for (int i:ans) cout<<i; cout<<"\n";
//			cerr<<chk(ans.size())<<"\n";
		}
		else cout<<"Impossible\n";
	}
}
namespace solve4 {
	void mian() {
		cout<<"Impossible\n";
	}
}
void mian() {
	scanf("%d%d%s",&n,&k,str+1);
//	cerr<<n<<" "<<k<<"\n";
	if (type<=3&&n<=15&&k<=200) return solve1::mian();
	if (*max_element(str+1,str+n+1)=='0') return solve2::mian(); 
	if (*min_element(str+1,str+n+1)=='1') return solve3::mian();
	return solve4::mian();
}
bool ORY; int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t; for (scanf("%d%d",&type,&t);t--;)
	mian();
	cerr<<"\n"<<abs(&MEM-&ORY)/1048576<<"MB";
	return 0;
}
/*
串串题，但是数据范围比较怪
给定长为 n 的串 s 和数 k，一个 t 是摩卡串仅当
s 为 t 的子串，并且 t 中恰好有 k 个子串的字典序严格小于 s
求一个最短的摩卡串。
n<=200,k<=3000,3s,2G
啊？ 

注意 s 是 t 的子串，所以应该看作 t 是 s 左右边加一些东西得到的
要注意这不是计数题。

一定和 s 为 t 子串这个限制有非常大的关系。 
 
#A 暴力 ok 15
#B s 全 0
那就是长度 < |s| 的全 0 串会被计入 k
要构造 t 使得最终长度最小
可以 O(k^2) DP。ok 15。要还原方案。 
#C s 全 1
这个就比较复杂了。只要 t 的一个子串开头不是连续的 |s| 个 1 就会计进贡献
也就是，对于 t 中一个子串 [p,min(p+|s|-1,m)]
如果它不是 |s| 个 1 就会产生 m-p+1 的贡献，否则会产生 |s|-1 的贡献 
限制是前一种的 p（如果不在开头的话）每次一定会连续出现至少 |s| 个，以及在结尾一定会有至少 |s|-1 个，后者至少要出现 1 次。
也可以 DP 啊！dp_{i} 表示当前贡献是 i 的最小 m 然后瞎转移。ok 15。也要还原方案。 
#D s 为 0000...111
可能没有最后的 1，但是一定有 0
t 的一个子串被计入的限制是，要么开头 0 的数量超过了 p，要么 0 的数量 =p 而且接下来连续 1 的数量 < n-p，要么总共就是 <p 个 0 

刚刚的特殊性质启发我们做一件事情
按某个顺序 dp t 的开头，维护 t 开头与 s 的匹配情况是什么
比如 dp_{i,l,r,j} 表示确定了 i 位，当前能确定下一部分为 s[l,r]+0/1，匹配过 j 个子串。
感觉是能拿一点分的（60?75?）但是时间确实不是很充足。 
*/
