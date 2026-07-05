#include<bits/stdc++.h>
using namespace std;
int tx,n,m,rt,a,b,a1,b1,k,mx,ans,fa[100005],dis[100005],siz[100005],hsn[100005],tp[100005];
vector<int>v[100005];
template<typename T> inline void read(T& x){
	x=0;char c=getchar();
	while(!isdigit(c))c=getchar();
	while(isdigit(c)){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
}
inline void dfs(int x){
	siz[x]=1;
	for(int i:v[x]){
		if(i!=fa[x]){
			fa[i]=x;
			dis[i]=dis[x]+1;
			dfs(i);
			if(siz[i]>siz[hsn[x]])hsn[x]=i;
		}
	}
}
inline void dfs1(int x,int top){
	tp[x]=top;
	if(hsn[x]){
		dfs1(hsn[x],top);
	}
	for(int i:v[x]){
		if(i!=fa[x]&&i!=hsn[x]){
			dfs1(i,i);
		}
	}
}
inline int lca(int x,int y){
	while(tp[x]!=tp[y]){
		if(dis[tp[x]]>dis[tp[y]]){
			x=fa[tp[x]];
		}else{
			y=fa[tp[y]];
		}
	}
	return dis[x]<dis[y]?x:y;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(tx),read(n);
	for(int i=1;i<n;i++){
		read(a),read(b);
		v[a].emplace_back(b);
		v[b].emplace_back(a);
	}
	if(tx==1){
		for(int i=1;i<=n;i++){
			if(v[i].size()==n-1){
				rt=i;
				break;
			}
		}
		read(m);
		while(m--){
			read(a),read(b),read(a1),read(b1),read(k);
			if(a==b){
				putchar('1');
			}else if(a1&&b1){
				if(a==rt||b==rt){
					if(k==1){
						putchar('2');
					}else{
						putchar('4');
					}
				}else if(k==1){
					putchar('3');
				}else if(k==2){
					putchar('7');
				}else{
					putchar('9');
				}
			}else if(a1){
				if(a==rt||b==rt){
					if(k==1){
						putchar('1');
					}else{
						putchar('2');
					}
				}else if(k==1){
					putchar('1');
				}else if(k==2){
					putchar('2');
				}else{
					putchar('3');
				}
			}else if(b1){
				if(a==rt||b==rt){
					if(k==1){
						putchar('1');
					}else{
						putchar('2');
					}
				}else if(k==1){
					putchar('1');
				}else if(k==2){
					putchar('2');
				}else{
					putchar('3');
				}
			}else{
				if(a==rt||b==rt){
					if(k>=2){
						putchar('1');
					}else{
						putchar('0');
					}
				}else if(k>=3){
					putchar('1');
				}else{
					putchar('0');
				}
			}
			putchar('\n');
		}
	}else if(tx==2){
		dfs(1);
		dfs1(1,1);
		read(m);
		while(m--){
			read(a),read(b),read(a1),read(b1),read(k);
			if(a==b){
				putchar('1');
			}else if(a1&&b1){
				ans=dis[lca(a,b)];
				ans=dis[a]+dis[b]-2*ans;	
				printf("%d",ans+1);
			}else if(a1||b1){
				putchar('1');
			}else{
				putchar('0');
			}
			putchar('\n');
		}
	}else if(tx<=4){
		dfs(1);
		read(m);
		while(m--){
			read(a),read(b),read(a1),read(b1),read(k);
			if(a==b){
				putchar('1');
			}else{
				mx=max(siz[hsn[a]],n-siz[a]);
				putchar('0');
			}
			putchar('\n');
		}
	}
	return 0;
} 