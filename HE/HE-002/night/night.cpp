#include<bits/stdc++.h>
#define ll long long 
//#define int long long
#define lep(a,b,c) for(int a=(b);a<=(c);a++)
using namespace std;
const int N=260,M=260;
const ll P=998244353;
ll read() {
	ll x=0;short f=1;char c=getchar();
	while(c<'0'||c>'9') { if(c=='-')f=-1;c=getchar(); }
	while(c>='0'&&c<='9') { x=x*10+c-'0';c=getchar(); }
	return x*f; 
}
bool MB_1;

int cid,T,n,m,a[N],b[N];

int sol;
vector<int > A,B;

deque<int > q;

void dfs(int len) {
	if(len==m) {
		while(!q.empty()) q.pop_back();
		lep(i,1,n) q.push_back(a[i]); 
		lep(i,0,n-m-1) {
			if(B[i]==1) {
				int x=q.front();q.pop_front();
				int y=q.front();q.pop_front();
				q.push_back(x^y);
			}
			else {
				int x=q.back();q.pop_back();
				int y=q.back();q.pop_back();
				q.push_front(x^y);
			}
		}
		bool fg=1;
		lep(i,1,m) {
			int x=q.front();q.pop_front();
			fg&=(x==b[i]);
		}
		if(fg) sol=1,A=B;
		return ;
	}
	if(sol) return;
	B.push_back(1),dfs(len-1),B.pop_back();
	B.push_back(2),dfs(len-1),B.pop_back();
}

bool MB_2;

signed main() {
//	cerr<<fabs(&MB_1-&MB_2)/1024/1024<<"MB\n";
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
//	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>cid>>T;
	while(T--) {
		n=read(),m=read();
		A.clear(),B.clear(),sol=0;
		lep(i,1,n) a[i]=read();lep(i,1,m) b[i]=read();
		if(cid<=2) {
			dfs(n);
			if(sol) {
				printf("Yes\n");
				for(int i:A) printf("%d ",i);
				printf("\n");
			}
			else printf("No\n");
		}
		else if(cid==3) {
			int x=0;
			for(int i=1;i<=n;i++) x^=a[i];
			if(x==b[1]) {
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("1 ");
				printf("\n");
			}
			else printf("No\n");
		}
		else if(cid<=6) {
			int xo=0,fg=1;
			lep(i,1,n) xo=xo^a[i];
			if(xo!=(b[1]^b[2])) fg=0;
			if(fg) {
				fg=0;
				lep(i,1,n) {
					int x=0;
					lep(j,i,n) {
						x^=a[j];
						if(x==b[1]||x==b[2]) fg=1;
					}
				}
			}
			if(fg) {
				printf("YES\n");
				lep(i,1,n-m) printf("1 ");
				printf("\n");
			}
			else printf("NO\n");
		}
		else  {
//			int fg=1,xo=0;
//			lep(i,1,m-1) fg&=(a[i]==b[i]);
//			for(int i=n;i>=m;i--) {
//				xo^=a[i];
//			}
//			if(xo==b[m]) fg&=1;
//			if(fg) {
//				int sz1=n-m+1,sz2=0;
//				int lc=1;
//				while(sz1!=1||sz2) {
//					if(sz1<=1&&sz2<=1) break;
//					if(lc==1) {
//						sz2+=sz1/2;cerr<<1<<" "<<sz1/2<<'\n';
//						sz1%=2;
//					}
//					else {
//						sz1+=sz2/2;cerr<<2<<" "<<sz2/2<<'\n';
//						sz2%=2;
//					}
//					lc^=1;
//				}
//				if(sz1==1&&sz2==0) fg=1;
//				else fg=0;
//			}
//			if(fg) {
//				printf("YES\n");
//				lep(i,1,n-m) printf("1 ");
//				printf("\n");
//			}
//			else 
			printf("NO\n");
		}
	}
	return 0;
}
