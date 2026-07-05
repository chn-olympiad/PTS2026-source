#include<map>
#include<set>
#include<cmath>
#include<queue>
#include<bitset>
#include<cstdio>
#include<random>
#include<vector>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#define ll long long
using namespace std;
#define IV void
#define cht 998244353
#define her1 20081214
#define ull unsigned long long
#define mem(x,val) memset(x,val,sizeof x)
#define F(i,j,n)for(register int i=j;i<=n;i++)
#define D(i,j,n)for(register int i=j;i>=n;i--)
#define E(i,now)for(register int i=first[now];i;i=e[i].nxt)
#define FL(i,j,n)for(register i64 i=j;i<=n;i++)
#define DL(i,j,n)for(register i64 i=j;i>=n;i--)
#define EL(i,now)for(register i64 i=first[now];i;i=e[i].nxt)
ll read(){
	ll ans=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')ans=ans*10+c-'0',c=getchar();
	return ans*f;
}
#undef ll
#include "assert.h"
mt19937_64 rnd(her1);
#include "functional"
using i64 = long long;
const int maxn = 1024;
i64 n,m,a[maxn],w[maxn],A[maxn];
bool f1[maxn],f2[maxn];
//mod 3 = 1 to
//mod 3 = 0 to and back
bool rev;
bitset<256>ckr[maxn][2],ckl[maxn][2];
bitset<256>nw[maxn][maxn],inw[maxn][maxn];

bool vis[maxn];
vector<i64>ans;
IV construct(i64 pos){
	i64 dl=0,dr=0,lp,rp;
	D(i,n,1)if(vis[i]){lp=i;dl=n-i;break;}
	F(i,n,2*n)if(vis[i]){rp=i;dr=i-n;break;}

	ans.clear();
	auto append=[&](){
		i64 now=lp,cc=0;
		while(1){
			i64 lst=-1;
			D(i,now-1,1)if(vis[i]){lst=i;break;}
			if(lst==-1)break;else if(lst==now-1)break;
			cc++;
			F(_,1,(now-lst)/3-1){
				ans.push_back(2);
				ans.push_back(2);
				ans.push_back(1);
			}
			ans.push_back(2);
			ans.push_back(2);
			now=lst;
		}
		F(i,1,cc)ans.push_back(1);
	};
	while(dl+dr>1){
		if(dl==0&&dr==2){
			append();
		}

		if(dl>1)dl-=2,dr++,ans.push_back(2);
		else dr-=2,dl++,ans.push_back(1);
	}

	if(!dl&&!dr)append();
	// puts("?");
	// for(auto x:ans)cout<<x<<endl;
	i64 now=rp;
	while(now!=pos){
		i64 lst=-1;
		F(i,now+1,2*n)if(vis[i]){lst=i;break;}
		if(lst==-1)break;else if(lst==now+1)break;
		F(_,1,(lst-now)/3){
			ans.push_back(1);
			ans.push_back(1);
			ans.push_back(2);
		}
		ans.push_back(1);
		now=lst;
	}
	i64 cc=0;
	while(1){
		i64 lst=-1;
		F(i,now+1,2*n)if(vis[i]){lst=i;break;}
		// cout<<lst<<' '<<now<<endl;
		if(lst==-1)break;else if(lst==now+1)break;
		F(_,1,(lst-now)/3-1){
			ans.push_back(1);
			ans.push_back(1);
			ans.push_back(2);
		}
		ans.push_back(1);
		ans.push_back(1);
		now=lst;
		cc++;
	}
	F(i,1,cc)ans.push_back(2);

	// i64 now;
	// if(!dl)now=lp;
	// else now=rp;
	// i64 cc=0;
	
	for(auto x:ans){
		if(rev)printf("%lld ",3-x);
		else printf("%lld ",x);
	}
	puts("");
}
bool ck1[maxn][maxn];
bool calc(){
	F(i,1,n)a[i]=a[i+n]=A[i];
	F(i,1,2*n)a[i]^=a[i-1];
	F(i,1,2*n)F(j,i,2*n){
		nw[i][j].reset();
		inw[i][j].reset();
		F(k,1,m)if((a[i]^a[j])==w[k])
			nw[i][j].set(k);
		F(k,1,m)if((a[i]^a[j])==w[m-k+1])
			inw[i][j].set(k);
	}
	F(now,1,2*n)F(t,now,2*n){
		// if(b&&t-1!=now)continue;

		i64 z=(t-now)%3,nd=0;
		if(now>=n)nd=2;
		else if(t<=n)nd=1;
		else{
			nd=2-(n-now)%3;
		}
		if(nd!=z)ck1[now][t]=0;
		else ck1[now][t]=1;		
	}

	i64 org=n;
	F(p,n,2*n){
		F(i,0,2*n+1)F(v,0,1){
			ckl[i][v].reset();
			ckr[i][v].reset();
		}
		ckr[p][0][0]=1;

		F(t,p,2*n){
			F(b,0,1){
				if(b==1){
					ckr[t+1][1]|=(ckr[t][b]<<1&nw[t][t+1]);
				}
				else{
					// for(i64 now=t+1;now<=2*n;now+=3){
					// 	F(z,0,m-1)if((a[now]^a[z])==w[z+1]&&)
					// 	ckr[now][b|(now-t==1)][z]|=(ckr[t][b][z-1]);
					// }
					F(z,0,m-1)if(ckr[t][b][z]){
					for(i64 now=t+1;now<=2*n;now+=3){
						if((a[now]^a[t])==w[z+1]){
							ckr[now][b|(now-t)==1][z+1]=1;
							if(now>t+1)break;
						}
					}
					}
				}
			}
		}
		ckl[p][0][0]=1;
		D(t,p,1)F(b,0,1){
			if(b==1){
			D(now,t-1,t-1)if(ck1[now][t]){
				if(b&&t-1!=now)continue;
				ckl[now][b|(t-now==1)]|=(ckl[t][b]<<1&inw[now][t]);
			}
			}
			else{
				// F(z,0,m-1)if(ckl[t][b][z]){
				// 	D(now,t-1,1)if(ck1[now][t]&&(w[m-z]==(a[now]^a[t]))){
				// 		ckl[now][b|(t-now==1)][z+1]=1;
				// 		if(now<t-1)break;
				// 	}
					D(now,t-1,1)if(ck1[now][t])
						ckl[now][b|(t-now==1)]|=(ckl[t][b]<<1&inw[now][t]);
				// }
			}
		}
		F(i,p,2*n)F(bl,0,1)F(br,0,1)F(d,0,m)if(ckl[i-n][bl][m-d]&&ckr[i][br][d]){
			F(o,1,2*n)vis[o]=0;
			{
				i64 now=i-n,nb=bl,nd=m-d;
				while(now!=p){
					vis[now]=1;
					F(t,now+1,p)F(b,0,1)if(
						(a[now]^a[t])==w[m-nd+1]&&ckl[t][b][nd-1]&&(b|(t-now==1))==nb
						&&ck1[now][t]
					){
						nb=b;now=t;nd--;
						goto ed;
					}
					ed:;
				}
				vis[p]=1;
			}
			{
				i64 now=i,nb=br,nd=d;
				while(now!=p){
					vis[now]=1;
					D(t,now-1,p)F(b,0,1)if(
						(a[now]^a[t])==w[nd]&&ckr[t][b][nd-1]&&(b|(now-t==1))==nb
						&&(now-t)%3==1
					){
						nb=b;now=t;nd--;
						goto ed2;
					}
					ed2:;
				}
				vis[p]=1;
			}
			puts("Yes");
			construct(p);
			return 1;
		}
	}


	return 0;
}
IV solve(){
	n=read();m=read();
	F(i,1,n)A[i]=read();
	F(i,1,m)w[i]=read();
	rev=0;if(calc())return;
	reverse(A+1,A+1+n);
	reverse(w+1,w+1+m);
	rev=1;if(calc())return;
	puts("No");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	read();i64 T=read();while(T--)solve();
	return 0;
}