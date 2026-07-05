#include<bits/stdc++.h>
using namespace std;

#define For(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<=(y);++i)
#define foR(i,x,y,...) for(int i=(x),##__VA_ARGS__;i>=(y);--i)
#define Rep(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<(y);++i)
typedef long long ll;
#define me(s,x) memset(s,x,sizeof s)
#define fi first
#define se second
#define pb emplace_back
#define PII pair<int,int>
const int N=1e5+5,M=2e3+5;
int C,n,m,rt;
vector<int> e[N];
int cnt[N],d[N],si[N];
int de[M][M];
ll res=0;
bool fl=0;
void dfs1(int u,int fa,int dep){
	d[u]=dep;
	si[u]=1;
	for(auto v:e[u]){
		if(v==fa) continue;
		dfs1(v,u,dep+1);
		de[u][++de[u][0]]=de[v][1];
		si[u]+=si[v];
	}
	sort(de[u]+1,de[u]+de[u][0]+1,greater<int>());
}
void dfs(int u,int fa,int cnt,int go){
	if(fl) return;
	if(u==go){
		res=cnt;
		fl=1;
		return;
	}
	for(auto v:e[u]){
		if(v==fa) continue;
		dfs(v,u,cnt+1,go);
	}
}
void MAIN(){
	cin>>n;
	Rep(i,1,n,u,v){
		cin>>u>>v;
		cnt[u]++,cnt[v]++;
		e[u].pb(v),e[v].pb(u);
	}
	if(C==1){
		For(i,1,n){
			if(cnt[i]==n-1){
				rt=i;
				break;
			}
		}
		cin>>m;
		while(m--){
			int s,t,op1,op2,r;
			cin>>s>>t>>op1>>op2>>r;
			if(op1==0){
				if(op2==0){
					if(s==rt&&t==rt) cout<<1<<endl;
					else if(s==rt){
						if(r==1) cout<<0<<endl;
						else cout<<1<<endl;
					}
					else if(t==rt){
						if(r==1) cout<<0<<endl;
						else cout<<1<<endl;
					}
					else{
						if(r>=3) cout<<1<<endl;
						else cout<<0<<endl;
					}
				}
				else{
					if(s==rt&&t==rt) cout<<1<<endl;
					else if(s==rt){
    					if(r==1) cout<<1<<endl;
    					else cout<<2<<endl;
					}
					else if(t==rt){
						if(r==1) cout<<1<<endl;
						else cout<<2<<endl;
					}
					else{
						if(r==1) cout<<1<<endl;
						if(r==2) cout<<2<<endl;
						if(r>=3) cout<<3<<endl;
					}
				}
			}
			else{
				if(op2==0){
					if(s==rt&&t==rt) cout<<1<<endl;
					else if(s==rt){
						if(r==1) cout<<1<<endl;
						else cout<<2<<endl;
					}
					else if(t==rt){
						if(r==1) cout<<1<<endl;
						else cout<<2<<endl;
					}
					else{
						if(r==1) cout<<1<<endl;
						if(r==2) cout<<2<<endl;
						if(r>=3) cout<<3<<endl;
					}
				}
				else{
					if(s==rt&&t==rt) cout<<1<<endl;
					else if(s==rt||t==rt){
						if(r==1) cout<<2<<endl;
						else cout<<4<<endl;
					}
					else{
						if(r==1) cout<<3<<endl;
						if(r==2) cout<<7<<endl;
						if(r>=3) cout<<9<<endl;
					}
				}
			}
		}
	}
	else if(C==2){
		cin>>m;
		while(m--){
			int s,t,op1,op2,r;
			cin>>s>>t>>op1>>op2>>r;
			if(op1==1&&op2==1){
				res=fl=0;
				dfs(s,-1,0,t);
				cout<<res+1<<endl;
			}
			else
			if(op2==1||op1==1)cout<<1<<endl;
			else{
				if(s==t) cout<<1<<endl;
				else cout<<0<<endl;
			}
		}
	}
	else if(C>=3&&C<=11||C==0){
		cin>>m;
		while(m--){
			int s,t,op1,op2,r;
			cin>>s>>t>>op1>>op2>>r;
			dfs1(s,-1,1);
			fl=0;
			bool kkk=0;
			int g_d=de[t][1];
			int rk=1;
			For(i,1,n){
				if(t==i) continue;
				if(g_d<de[i][1]) ++rk;
				else if(g_d==de[i][1]){
					For(i,1,min(de[t][0],de[i][0])){
						if(de[t][0]<de[i][0]){
							++rk;
							fl=1;
							break;
						}
						else if(de[t][0]>de[i][0]){
							kkk=1;
							break;
						}
					}
					if(!fl&&!kkk){
						if(de[t][0]<de[i][0]||si[t]<si[i]) rk++;
					}
				}
			}
//			cout<<rk<<endl;
			cout<<(rk<=r)<<endl;
		}
	}
}int main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(nullptr),cout.tie(nullptr);
	int t=1;cin>>C;while(t--){
		MAIN();
	}
	return 0;
}