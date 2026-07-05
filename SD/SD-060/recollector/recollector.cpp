#include<bits/stdc++.h>
#define rd read()
#define ll long long
#define for_(a,b,c) for(int a=b;a<=c;++a)
#define For_(a,b,c) for(int a=b;a>=c;--a)
#define pb push_back
#define pi pair<ll,ll>
#define fs first
#define sc second
#define il inline
#define Cmax(a,b) (a=max(a,(b)))
#define Cmin(a,b) (a=min(a,(b)))
#define Cadd(a,b) (a=(a+(b))%MD)
#define Csub(a,b) (a=(a+MD-(b))%MD)
#define Cmul(a,b) (a=(a*(b))%MD)
#define lowbit(x) ((x)&(-(x)))
using namespace std;
	int TESTID,n;
	const int N=5010,MD=998244353;
	vector<int>e[N];
	int sz[N],ht[N];
	ll fp(ll a,ll n){
		ll s=1;
		while(n){
			if(n&1)Cmul(s,a);
			Cmul(a,a);n>>=1;
		}
		return s;
	}
	ll ans=0;
	ll p[N][N],pre[N][N],suf[N][N],g[N][N];
	ll psmht[N],ssmht[N];
	ll inv[N<<1];
	ll dep[N];
	void dfs(int x,int pa){
		dep[x]=dep[pa]+1;
		//init st
		int son=e[x].size()-(x==1?1:2);
		for_(k,1,son)if(e[x][k]==pa)swap(e[x][k],e[x].back());e[x][son+1]=0;
		//init ed
		sz[x]=1;ht[x]=1;
		ll smht=0;
		for_(k,1,son){
			int y=e[x][k];
			dfs(y,x);
			Cmax(ht[x],ht[y]+1);
			sz[x]+=sz[y];
			smht+=ht[y];
		}
		psmht[0]=0;
		pre[0][0]=1;
		suf[son+1][0]=1;
		for_(k,1,son){
			int y=e[x][k];
			for_(lf,0,psmht[k-1]){
				if(!pre[k-1][lf])continue;
				for_(c,1,ht[y]){
					(pre[k][lf+c]+=pre[k-1][lf]*p[y][c]%MD)%=MD;
				}
			}
			psmht[k]=psmht[k-1]+ht[y];
		}
		ssmht[son+1]=0;
		For_(k,son,1){
			int y=e[x][k];
			for_(rt,0,ssmht[k+1]){
				if(!suf[k+1][rt])continue;
				for_(c,1,ht[y]){
					(suf[k][rt+c]+=suf[k+1][rt]*p[y][c]%MD)%=MD;
				}
			}
			ssmht[k]=ssmht[k+1]+ht[y];
		}
		for_(k,1,son){
			int y=e[x][k];
			for_(lf,0,psmht[k-1]){
				if(k-1!=0&&lf==0)continue;
				if(!pre[k-1][lf])continue;
				for_(rt,0,ssmht[k+1]){
					if(k+1!=son+1&&rt==0)continue;
					(g[k][lf+rt]+=pre[k-1][lf]*suf[k+1][rt]%MD)%=MD;
				}
			}
		}
//		cout<<" in "<<x<<"\n";
//		for_(k,1,son)cout<<e[x][k]<<" \n"[k==son];
//		for_(k,1,son){
//			cout<<"y= "<<e[x][k]<<"\n";
//			for_(i,0,smht)cout<<"g "<<i<<" = "<<g[k][i]<<"  ";
//			cout<<"\n\n";
//		}
		for_(k,1,son){
			int y=e[x][k];
			for_(ot,0,smht){
				if(!g[k][ot])continue;
				for_(len,1,ht[x]){
					(p[x][len]+=p[y][len-1]*g[k][ot]%MD*(len-1)%MD*inv[len-1+ot]%MD)%=MD;
//					if(x==2&&len==2){
//						cout<<"x2len2 "<<y<<" "<<ot<<" "<<p[y][len-1]<<" "<<g[k][ot]<<" "<<(len-1)<<" /"<<len-1+ot<<"\n";
//						cout<<"!!! "<<p[2][2]<<"\n";
//					}
				}
			}
		}
		for_(k,1,son){
			int y=e[x][k];
			for_(c,1,ht[y]){
				if(!p[y][c])continue;
				for_(ot,0,smht){
					(ans+=sz[y]*p[y][c]%MD*g[k][ot]%MD*c%MD*inv[c+ot]%MD)%=MD;
//					cout<<"upd ans "<<y<<" "<<c<<" "<<ot<<"  "<<(sz[y]*p[y][c]%MD*g[k][ot]%MD*c%MD*inv[c+ot]%MD)<<"\n";
//					cout<<"more sp "<<sz[y]<<" "<<p[y][c]<<" "<<g[k][ot]<<" "<<c<<" "<<inv[c+ot]<<"\n";
				}
			}
		}
		//init
		for_(k,1,son){
			int y=e[x][k];
			for_(lf,0,psmht[k-1]){
				for_(c,0,ht[y]){
					pre[k][lf+c]=0;
				}
			}
		}
		For_(k,son,1){
			int y=e[x][k];
			for_(rt,0,ssmht[k+1]){
				for_(c,0,ht[y]){
					suf[k][rt+c]=0;
				}
			}
		}
		for_(k,1,son){
			int y=e[x][k];
			for_(lf,0,psmht[k-1]){
				for_(rt,0,ssmht[k+1]){
					g[k][lf+rt]=0;
				}
			}
		}
		for_(k,0,son+1)for_(i,0,smht)pre[k][i]=0;
		For_(k,son+1,0)for_(i,0,smht)suf[k][i]=0;
		for_(k,1,son)for_(i,0,smht)g[k][i]=0;
		for_(k,1,son)psmht[k]=0;
		for_(k,1,son)ssmht[k]=0;
		if(!son)p[x][1]=1;
	}
//	void RP(ll x){
//		for_(i,0,300)for_(j,1,300){
//			if(1ll*i*inv[j]%MD==x){
//				cout<<i<<"/"<<j;
//				return;
//			}
//		}
//	}
	il ll read(){ll d=0;int f=0;char ch=getchar();while(!isdigit(ch)){if(ch=='-')f=1;ch=getchar();}while(isdigit(ch)){d=d*10+ch-'0';ch=getchar();}return f?-d:d;}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	TESTID=rd;
	For_(TT,rd,1){
		for_(i,1,n)e[i].clear(),sz[i]=0,ht[i]=0;
		n=rd;
		for_(i,1,n<<1)inv[i]=fp(i,MD-2);
		for_(i,1,n)e[i].pb(0);
		for_(i,1,n-1){
			int x=rd,y=rd;
			e[x].pb(y);e[y].pb(x);
		}
		ans=0;
		dep[0]=-1;
		dfs(1,0);
		ll res=0;
		for_(i,1,n)Cadd(res,dep[i]);
//		cout<<"res "<<res<<"\n";
		ans=(res-ans+MD)%MD;
		cout<<ans<<"\n";
		for_(i,1,n)for_(j,1,n)p[i][j]=0;
//		RP(ans);cout<<"\n";
//		for_(i,1,n){
//			for_(j,1,n){
//				if(p[i][j]){
//					cout<<i<<" "<<j<<"  ";
//					RP(p[i][j]);cout<<"\n";
//				}
//			}
//		}
//		RP(499122178);
	}
	
	
	
	
	
	
	
	return 0;
}
