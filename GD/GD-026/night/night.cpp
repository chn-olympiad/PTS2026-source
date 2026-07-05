#include<bits/stdc++.h>
#define Mp make_pair
#define eb emplace_back
#define il inline
#define fi first
#define se second
#define gc getchar
#define pc putchar
#define mems(x,y) memset(x,y,sizeof x)
#define rep(i,x,y) for(int i=x;i<=y;i++)
#define drep(i,x,y) for(int i=x;i>=y;i--)
#define go(i,u) for(int i=head[u];i;i=e[i].nxt)
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N=307,M=-1,inf=0x3f3f3f3f,mod=0;
const ll INF=1ll*inf*inf;
int n,m,a[N],b[N];
int Case;
namespace s1{
	void solve(){
		int mask=1<<(n-m);
		rep(S,0,mask-1){
			deque<int> q;
			rep(i,1,n){
				q.eb(a[i]);
			}
			rep(i,1,n-m){
				if(S>>(i-1)&1){
					int x=q.front();q.pop_front();
					int y=q.front();q.pop_front();
					q.push_back(x^y);
				}else{
					int x=q.back();q.pop_back();
					int y=q.back();q.pop_back();
					q.push_front(x^y);
				}
			}
			bool fl=1;
			rep(i,1,m){
				if(b[i]!=q.front()){
					fl=0;
				}
				q.pop_front();
			}
			if(fl){
				puts("Yes");
				rep(i,1,n-m){
					printf("%d ",((S>>(i-1)&1)^1)+1);
				}
				puts("");
				return;
			}
		}
		puts("No");
	}
}
namespace s2{
	void solve(){
		rep(i,1,n){
			a[i]^=a[i-1];
		}
		if(a[n]==b[1]){
			puts("Yes");
		}else{
			puts("No");
		}
	}
}
namespace s3{
	bool dp[N][N];
	int s[N];
	void work(int x,int y,int op=0){
		if(x==1&&y==0){
			return;
		}
		if(x>1&&dp[x-2][y+1]){
			printf(op?"2 ":"1 ");
			work(x-2,y+1,op);
		}else{
			assert(y>1);
			printf(op?"1 ":"2 ");
			work(x+1,y-2,op);
		}
	}
	void solve(){
		rep(i,0,n){
			rep(j,0,n){
				dp[i][j]=0;
			}
		}
		dp[1][0]=1;
		rep(i,2,n){
			rep(j,0,i){
				if(j>1){
					dp[j][i-j]|=dp[j-2][i-j+1];
				}
				if(i-j>1){
					dp[j][i-j]|=dp[j+1][i-j-2];
				}
			}
		}
//		printf("%d\n",dp[49][0]);
		rep(i,1,n){
			s[i]=s[i-1]^a[i];
		}
		rep(i,1,n){
			rep(j,i,n){
				int len=(j-i+1);
				if((s[j]^s[i-1])==b[1]&&(len/2-1)%3==0&&dp[i-1][n-j]){
					puts("Yes");
					work(i-1,n-j);
					rep(_,1,i/2){
						printf("2 ");
					}
					rep(_,1,i/6){
						printf("1 1 2 ");
					}
					puts("");
					return;
				}
				if((s[j]^s[i-1])==b[2]&&(len-1)%3==0&&dp[i-1][n-j]){
					puts("Yes");
					work(i-1,n-j);
					rep(_,1,i/3){
						printf("2 2 1 ");
					}
					puts("");
					return;
				}
				if((s[j]^s[i-1])==b[1]&&(len-1)%3==0&&dp[n-j][i-1]){
					puts("Yes");
					work(n-j,i-1,1);
					rep(_,1,i/3){
						printf("1 1 2 ");
					}
					puts("");
					return;
				}
				if((s[j]^s[i-1])==b[2]&&(len/2-1)%3==0&&dp[n-j][i-1]){
					puts("Yes");
					work(n-j,i-1,1);
					rep(_,1,i/2){
						printf("1 ");
					}
					rep(_,1,i/6){
						printf("2 2 1 ");
					}
					puts("");
					return;
				}
			}
		}
		puts("No");
	}
}
void ntym(){
	scanf("%d%d",&n,&m);
	rep(i,1,n){
		scanf("%d",&a[i]);
	}
	rep(i,1,m){
		scanf("%d",&b[i]);
	}
	if(Case<=2){
		s1::solve();
	}else if(Case==3){
		s2::solve();
	}else if(Case<=6){
		s3::solve();
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t=1;
	scanf("%d%d",&Case,&t);
	while(t--){
		ntym();
	}
}
