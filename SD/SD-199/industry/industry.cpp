#include<bits/stdc++.h>
using namespace std;
struct edge{
	long long x,y;
}e[100010];
vector<long long> edges[100010];
long long c,n,m,s,t,r,ox,oy,rt = 0;
long long vis[100010];
long long ss[100010],tt[100010],tops = 0,topt = 0,res = 0;
inline void dfs(long long x,long long sum,long long from){
	if(x==t){
		res = sum;
		return;
	}
	for(auto y : edges[x]){
		if(y==from) continue;
		dfs(y,sum+1,x);
		if(res) return;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%lld",&c);
	scanf("%lld",&n);
	for(int i = 1;i<n;i++){
		long long u,v;
		scanf("%lld %lld",&u,&v);
		edges[u].push_back(v);
		edges[v].push_back(u);
		e[i].x = u,e[i].y = v;
	}
	if(c==1){
		for(int i = 1;i<n;i++){
			vis[e[i].x]++,vis[e[i].y]++;
		}
		for(int i = 1;i<=n;i++){
			if(vis[i]==n-1) rt = i;
		}
	}
	scanf("%lld",&m);
	for(int i = 1;i<=m;i++){
		scanf("%lld %lld %lld %lld %lld",&s,&t,&ox,&oy,&r);
		if(c==1){
			tops = 0,topt = 0;
			if(ox==0) ss[++tops] = s;
			else{
				if(s!=rt&&t!=rt) ss[++tops] = s,ss[++tops] = rt,ss[++tops] =  t;
				else{
					ss[++tops] = s,ss[++tops] = t;
				}
			}
			if(oy==0) tt[++topt] = t;
			else{
				if(s!=rt&&t!=rt) tt[++topt] = s,tt[++topt] = rt,tt[++topt] =  t;
				else{
					tt[++topt] = s,tt[++topt] = t;
				}
			}	
			sort(ss+1,ss+tops+1);
			sort(tt+1,tt+topt+1);
			if(r==1){
				long long ans = 0;
				for(int j = 1;j<=tops;j++){
					if(ss[j]==ss[j-1]) continue;
					bool ok = 0;
					for(int k = 1;k<=topt;k++){
						if(tt[k]==tt[k-1]) continue;
						if(tt[k]==ss[j]) ok = 1;
					}
					if(ok){
						ans++;
					}
				}
				cout<<ans<<endl;
			}
			else{
				long long ans = 0;
				if(r==2){
					for(int j = 1;j<=tops;j++){
						if(ss[j]==ss[j-1]) continue;
						if(ss[j]==rt){
							ans+=topt;
						}
						else{
							for(int k = 1;k<=topt;k++){
								if(tt[k]==tt[k-1]) continue;
								if(tt[k]==rt||tt[k]==ss[j]) ans++;
							}
						}
					}
				}
				else{
					ans+=tops*topt;
				}
				cout<<ans<<endl;
			}
		}
		else{
			res = 0;
			if(c==2){
				if(ox==0&&oy==0){
					if(s!=t) cout<<0<<endl;
					else cout<<1<<endl;
				}
				else{
					if(ox==1&&oy==0||ox==0&&oy==1) cout<<1<<endl;
					else dfs(s,0,1),cout<<res<<endl;
				}
			}
		}
	}
	return 0;
}
