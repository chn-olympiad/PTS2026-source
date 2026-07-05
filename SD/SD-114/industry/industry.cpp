#include<bits/stdc++.h>
using namespace std;
const int N=100010;
namespace sub_1{
	vector<int> e[N];
	int d[N],dis[N];
	void work(){
		int n;
		scanf("%d",&n);
		int x,y;
		for(int i=1;i<n;i++){
			scanf("%d%d",&x,&y);
			e[x].push_back(y);
			e[y].push_back(x);
			d[x]++;
			d[y]++;
		}
		int rt=0;
		for(int i=1;i<=n;i++){
			if(d[i]==n-1){
				rt=i;
				break;
			}
		}
		for(int i=1;i<=n;i++){
			dis[i]=(rt==i?0:1);
		}
//		printf("Rt: %d\n",rt);
		int q;
		scanf("%d",&q);
		int s,t,op1,op2,r;
		while(q--){
			scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&r);
			vector<int> S,T;
			if(op1==0){
				S={s};
			}else{
				if(s==t){
					S={s};
				}else{
					if(s==rt||t==rt){
						S={s,t};
					}else{
						S={s,rt,t};
					}
				}
			}
			if(op2==0){
				T={t};
			}else{
				if(s==t){
					T={t};
				}else{
					if(s==rt||t==rt){
						T={s,t};
					}else{
						T={s,rt,t};
					}
				}
			}
//			printf("T: ");
//			for(auto i:T){
//				printf("%d ",i);
//			}
//			printf("\n");
			int ans=0;
			for(auto i:S){
				for(auto j:T){
					ans+=((i==j?1:(dis[i]+dis[j]+1))<=r);
				}
			}
			printf("%d\n",ans);
		}
	}
}
namespace sub_2{
	vector<int> e[N];
	int f[N][30],dep[N];
	int cnt[N];
	void dfs(int u,int fa){
		cnt[u]++;
		f[u][0]=fa;
		dep[u]=dep[fa]+1;
		for(int i=1;i<=28;i++){
			f[u][i]=f[f[u][i-1]][i-1];
		}
		for(auto v:e[u])if(v!=fa){
			dfs(v,u);
		}
	}
	int dis(int x,int y){
		if(dep[x]<dep[y]){
			swap(x,y);
		}
		int ans=1;
		for(int i=28;i>=0;i--)if(dep[f[x][i]]>=dep[y]){
			x=f[x][i];
			ans+=(1<<i);
		}
		if(x==y){
			return ans;
		}
		for(int i=28;i>=0;i--)if(f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i];
			ans+=(1<<(i+1));
		}
		return ans+2;
	}
	void work(){
		int n;
		scanf("%d",&n);
		int x,y;
		for(int i=1;i<n;i++){
			scanf("%d%d",&x,&y);
			e[x].push_back(y);
			e[y].push_back(x);
		}
		dfs(1,0);
		int q;
		scanf("%d",&q);
		int s,t,op1,op2,r;
		while(q--){
			scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&r);
			if(op1==0&&op2==0){
				if(s==t){
					printf("1\n");
				}else{
					printf("0\n");
				}
			}else if(op1+op2==1){
				printf("1\n");
			}else{
				printf("%d\n",dis(s,t));
			}
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	scanf("%d",&c);
	if(c==1){
		sub_1::work();
	}else if(c==2){
		sub_2::work();
	}
	return 0;
}
