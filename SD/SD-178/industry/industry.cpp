#include <bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=1e5+5;
int C,n,m,aa,ab,ax,ay,ar,tsxzyi,fa[N],sz[N],hsn[N],tsxzsan,f[N][25],dep[N];
vector<int>v[N];
pair<string,int> tsxzwu[N];
vector<string>OWO;
void dfs(int st,int Fa){
	dep[st]=dep[Fa]+1;
	fa[st]=Fa;
	for(int i=0;i<v[st].size();i++){
		int x=v[st][i];
//		cerr<<v[st].size()<<" "<<st<<" "<<x<<endl;
		if(x==Fa){
			continue;
		}
//		cerr<<"ppp"<<endl;
		dfs(x,st);
		sz[st]+=sz[x];
		if(sz[x]>sz[hsn[st]]){
			hsn[st]=x;
		}
	}
	if(sz[st]==0){
		sz[st]=1;
	}
}
void dfs2(int st,int Fa){
	for(int i=0;i<v[st].size();i++){
		int x=v[st][i];
//		cerr<<v[st].size()<<" "<<st<<" "<<x<<endl;
		if(x==Fa){
			continue;
		}
//		cerr<<"ppp"<<endl;
		dfs2(x,st);
	}
	OWO.push_back(tsxzwu[st].first);
}
void dfs1(int st,int Fa){
	for(int i=0;i<v[st].size();i++){
		int x=v[st][i];
//		cerr<<v[st].size()<<" "<<st<<" "<<x<<endl;
		if(x==Fa){
			continue;
		}
//		cerr<<"ppp"<<endl;
		dfs1(x,st);
	}
	if(st!=Fa&&v[st].size()==1){
		if(st==ab){
			tsxzwu[st]={"b",n+1};
			return;
		}
		tsxzwu[st]={"b",st};
		return;
	}
	string qqq="";
	OWO.clear();
	dfs2(st,Fa);
	sort(OWO.begin(),OWO.end());
	qqq+="a";
	for(int i=0;i<OWO.size();i++){
		if(OWO[i]=="b"){
			qqq+=OWO[i];
		}
	}
	for(int i=OWO.size()-1;i>=0;i--){
		if(OWO[i]!="b"){
			qqq+=OWO[i];
		}
	}
	qqq+="a";
	if(st==ab){
		tsxzwu[st]={qqq,n+1};
	}else{
		tsxzwu[st]={qqq,st};
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>aa>>ab;
		v[aa].push_back(ab);
		v[ab].push_back(aa);
	}
	if(C==1){
		for(int i=1;i<=n;i++){
			if(v[i].size()==n-1){
				tsxzyi=i;
			}
		}
	}else if(C==3||C==4){
		for(tsxzsan=1;tsxzsan<=n;tsxzsan++){
			if(v[tsxzsan].size()>=2){
				break;
			}
		}
		dfs(tsxzsan,tsxzsan);
	}else if(C==2){
		dfs(1,1);
		for(int i=2;i<=n;i++){
			f[i][0]=fa[i];
		}
		for(int i=1;i<=24;i++){
			for(int j=2;j<=n;j++){
				f[j][i]=f[f[j][i-1]][i-1];
			}
		}
	}
	cin>>m;
	while(m--){
		cin>>aa>>ab>>ax>>ay>>ar;
		if(C==1){
			if(aa==ab){
				cout<<1<<endl;
			}else{
				if(aa==tsxzyi){
					if(ar>=2){
						if(ax==1&&ay==1){
							cout<<4<<endl;
							continue;
						}else if(ax==1||ay==1){
							cout<<2<<endl;
							continue;
						}
						cout<<1<<endl;
					}else{
							if(ax==1&&ay==1){
								cout<<2<<endl;
								continue;
							}else if(ax==1||ay==1){
								cout<<1<<endl;
								continue;
							}
						cout<<0<<endl;
					}
				}else{
					if(ab==tsxzyi){
						if(ar>=2){
							if(ax==1&&ay==1){
								cout<<4<<endl;
								continue;
							}else if(ax==1||ay==1){
								cout<<2<<endl;
								continue;
							}
							cout<<1<<endl;
						}else{
							if(ax==1&&ay==1){
								cout<<2<<endl;
								continue;
							}else if(ax==1||ay==1){
								cout<<1<<endl;
								continue;
							}
							cout<<0<<endl;
						}
					}else{
						if(ar>=3){
							if(ax==1&&ay==1){
								cout<<9<<endl;
								continue;
							}else if(ax==1||ay==1){
								cout<<3<<endl;
								continue;
							}
							cout<<1<<endl;
						}else if(ar==1){
							if(ax==1&&ay==1){
								cout<<3<<endl;
								continue;
							}else if(ax==1||ay==1){
								cout<<1<<endl;
								continue;
							}
							cout<<0<<endl;
						}else{
							if(ax==1&&ay==1){
								cout<<7<<endl;
								continue;
							}else if(ax==1||ay==1){
								cout<<2<<endl;
								continue;
							}
							cout<<0<<endl;
						}
					}
				}
			}
		}else if(C==2){
			if(ax==1&&ay==1){
				int bz=24;
				int l=0;
				if(dep[aa]<dep[ab]){
					swap(aa,ab);
				}
				while(bz>=0){
//					if(m==25743){
//						cerr<<l<<" "<<dep[f[aa][bz]]<<" "<<dep[ab]<<endl;
//					}
					if(dep[f[aa][bz]]>=dep[ab]){
						aa=f[aa][bz];
						l+=(1<<bz);
					}
					bz--;
				}
				bz=24;
				while(bz>=0){
//					if(m==25743){
//						cerr<<f[aa][bz]<<" "<<f[ab][bz]<<endl;
//					}
					if(f[aa][bz]!=f[ab][bz]){
						aa=f[aa][bz],ab=f[ab][bz];
						l+=(1<<bz);
						l+=(1<<bz);
					}
					bz--;
				}
				if(aa!=ab){
					l+=2; 
				}
				l++;
				cout<<l<<endl;
			}else if(ax==0&&ay==0){
				if(aa==ab){
					cout<<1<<endl;
				}else{
					cout<<0<<endl;
				}
			}else{
				cout<<1<<endl;
			}
		}else if(C==3||C==4){
			if(aa==ab){
				cout<<1<<endl;
				continue;
			}
			if(aa==tsxzsan){
				if(sz[hsn[aa]]==sz[ab]){
					cout<<1<<endl;
				}else{
					cout<<0<<endl;
				}
			}else{
				if(fa[aa]==ab){
					int s=sz[tsxzsan],x=sz[aa];
					if(s-x>=sz[hsn[aa]]){
//						cerr<<"a";
						cout<<1<<endl;
					}else{
//						cerr<<"b";
						cout<<0<<endl;
					}
				}else if(fa[ab]==aa){
					int s=sz[tsxzsan],x=sz[aa];
					if(sz[hsn[aa]]==sz[ab]&&s-x<=sz[ab]){
//						cerr<<"c";
						cout<<1<<endl;
					}else{
//						cerr<<"d";
						cout<<0<<endl;
					}
				}else{
//					cerr<<"e";
					cout<<0<<endl;
				}
			}
		}else if(C>=5&&C<=8){
			dfs1(aa,aa);
			sort(tsxzwu+1,tsxzwu+n+1);
			bool dd=1,ddd=1;
			for(int i=n;i>=1;i--){
//				cerr<<tsxzwu[i].first<<" "<<tsxzwu[i].second<<endl;
				if(tsxzwu[i].first=="b"){
					continue;
				}
					ar--;
				if(tsxzwu[i].second==n+1){
					if(ar>=0){
					dd=0;
						
					}
					ddd=0;
				}
			}
			ar--;
			if(ddd&&ar>=0){
				cout<<1<<endl;
				continue;
			}
			if(dd){
				cout<<0<<endl;
			}else{
				cout<<1<<endl;
			}
		}
	}
	return 0;
}
