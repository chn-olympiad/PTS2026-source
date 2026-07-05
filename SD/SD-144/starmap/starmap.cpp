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

#include"starmap.h"

inline ull at(ull s,int i){return (s>>i)&1;}

int testid,T;
void init(int __testid,int __T){
	testid=__testid;
	T=__T;
}

const int maxn=505;

int N,M,K,P;
bitset<maxn> e[maxn];

void starmap(int __N,int __M,int __K,int __P,vector<int> __u,vector<int> __v){
	N=__N,M=__M,K=__K,P=__P;

	for(int i=1;i<=N;i++){
		for(int j=1;j<=N;j++){
			e[i][j]=i!=j;
		}
	}

	for(int i=0;i<M;i++){
		int x=__u[i],y=__v[i];
		e[x][y]=e[y][x]=!e[x][y];
	}

	if(K==2){
		cerr<<"K=2\n";
		report(N*(N-1)/2);
		for(int i=1;i<=N;i++){
			for(int j=i+1;j<=N;j++) if(e[i][j]){
				invert({i,j});
			}
		}
		return;
	}

	if(K==3){
		cerr<<"K=3\n";
		static set<int> st[maxn];
		vector<vector<int> > ans;
		for(int i=1;i<=N;i++){
			st[i].clear();
			for(int j=1;j<=N;j++) if(e[i][j]){
				st[i].insert(j);
			}
		}
		auto flp=[&](int i,int j){
			if(st[i].count(j)){
				st[i].erase(j);
				st[j].erase(i);
			}
			else{
				st[i].insert(j);
				st[j].insert(i);
			}
		};
		auto op=[&](int i,int j,int k){
			flp(i,j);
			flp(j,k);
			flp(k,i);
			ans.pb({i,j,k});
		};
		while(1){
			bool flag=0;
			for(int i=1;i<=N;i++) if(st[i].size()>=2){
				vector<int> vc;
				for(auto j:st[i]) vc.pb(j);
				for(int j=0;j+1<int(vc.size());j+=2){
					op(i,vc[j],vc[j+1]);
				}
				flag=1;
			}
			if(!flag) break;
		}
		int sum=0;
		for(int i=1;i<=N;i++){
			sum+=int(st[i].size());
		}
		sum=N*(N-1)/2-sum/2;
		report(sum);
		for(auto i:ans) invert(i);
		return;
	}

	if(N<=8){
		cerr<<"N<=8\n";
//		cerr<<"e =\n";
//		for(int i=1;i<=N;i++) cerr<<e[i]<<"\n";
		int id[20][20]={},idn=0;
		for(int i=1;i<=N;i++){
			for(int j=i+1;j<=N;j++){
				id[i][j]=idn++;
			}
		}
		cerr<<"idn = "<<idn<<"\n";
		vector<int> mask;
		for(int i=0;i<(1<<N);i++){
			if(ppc(i)==K){
				mask.pb(i);
			}
		}
		typedef bitset<30> info;
		info a[30];
		int V=idn;
		cerr<<"V = "<<V<<"\n";
		auto Insert=[&](info x){
			for(int i=V-1;~i;i--){
				if(!x[i]) continue;
				if(!a[i][i]){
					a[i]=x;
					return 1;
				}
				x^=a[i];
			}
			return 0;
		};
		vector<vector<int> > ans;
		vector<int> vc;
		info b[1<<10];
		for(auto s:mask){
			for(int i=1;i<=N;i++) if(at(s,i-1)){
				for(int j=i+1;j<=N;j++) if(at(s,j-1)){
					b[s][id[i][j]]=1;
				}
			}
			if(Insert(b[s])){
				vc.pb(s);
			}
		}
//		cerr<<vc.size()<<"\n";
//		cerr<<"vc = ";
//		for(auto s:vc) cerr<<s<<" ";
//		cerr<<"\n";
		int n=int(vc.size());
		bitset<30> vis,VIS,E;
		int Min=114514;
		for(int i=1;i<=N;i++){
			for(int j=i+1;j<=N;j++) if(e[i][j]){
//				cerr<<i<<" "<<j<<"\n";
				E[id[i][j]]=1;
			} 
		}
//		cerr<<"E0 = "<<E<<"\n";
		auto dfs=[&](int p,auto &&self)->void {
			if(p==n){
				int now=int(E.count());
				if(now<Min){
					Min=now;
					VIS=vis;
				}
				return;
			}
			vis[p]=0;
			self(p+1,self);
			vis[p]=1;
			E^=b[vc[p]];
			self(p+1,self);
			E^=b[vc[p]];
		};
		dfs(0,dfs);
//		cerr<<"VIS = "<<VIS<<"\n";
//		cerr<<"Min = "<<Min<<"\n";
//		cerr<<"n = "<<n<<"\n";
		for(int i=0;i<n;i++){
//			cerr<<"i = "<<i<<"\n";
			if(VIS[i]){
				vector<int> tmp;
				for(int j=1;j<=N;j++) if(at(vc[i],j-1)){
					tmp.pb(j);
				}
				ans.pb(tmp);
			}
		}
//		cerr<<"ok\n";
		int sum=N*(N-1)/2-Min;
//		cerr<<"sum = "<<sum<<"\n";
		report(sum);
		for(auto i:ans) invert(i);
		return;
	}

	cerr<<"???\n";

	auto flp=[&](int i,int j){
		e[i][j]=e[j][i]=!e[i][j];
	};

	auto op=[&](int a,int b,int c,int d){
		flp(a,b);
		flp(b,c);
		flp(c,d);
		flp(d,a);
//		cerr<<"op "<<a<<" "<<b<<" "<<c<<" "<<d<<"\n";
	};
	while(1){
		bool flag=0;
		for(int i=1;i<=N;i++){
			for(int j=1;j<=N;j++) if(j!=i){
				for(int k=1;k<=N;k++) if(k!=i&&k!=j){
					for(int l=1;l<=N;l++) if(l!=i&&l!=j&&l!=k){
						int c=0;
						c+=e[i][j];
						c+=e[j][k];
						c+=e[k][l];
						c+=e[l][i];
						if(c>=3){
							op(i,j,k,l);
							flag=1;
						}
					}
				}
			}
		}
		if(flag) continue;
		for(int i=1;i<=N;i++){
			for(int j=1;j<=N;j++) if(i!=j&&e[i][j]){
				for(int k=1;k<=N;k++) if(i!=k&&j!=k&&e[j][k]){
					for(int x=1;x<=N;x++) if(x!=i&&x!=j&&x!=k){
						for(int y=1;y<=N;y++) if(x!=y&&e[x][y]){
							for(int z=1;z<=N;z++) if(i!=z&&k!=z&&x!=z&&y!=z&&e[y][z]){
								op(i,j,k,z);
								op(x,y,z,i);
								flag=1;
							}
						}
					}
				}
			}
		}
//		int x=0,y=0,z=0;
//		for(int i=1;i<=N;i++){
//			for(int j=1;j<=N;j++) if(i!=j&&e[i][j]){
//				for(int k=i+1;k<=N;k++) if(j!=k&&e[j][k]){
//					if(x){
//						op(i,j,k,z);
//						op(x,y,z,i);
//						flag=1;
//						x=y=z=0;
//					}
//					else{
//						x=i,y=j,z=k;
//					}
//				}
//			}
//		}
		if(!flag) break;
	}
	int sum=0;
	for(int i=1;i<=N;i++){
		sum+=int(e[i].count());
	}
	sum=N*(N-1)/2-sum/2;
	report(sum);
}
