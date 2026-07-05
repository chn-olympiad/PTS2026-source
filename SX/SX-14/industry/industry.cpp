#include<bits/stdc++.h>
#define int long long
using namespace std;
int c;
int n,u,v;
int f[100005],cnt,siz[100005],da[100005][25],dep[100005];
struct P{
	int v;
	int nxt;
	int fa;
}e[200005];
int m,s,t,ox,oy,r;
void insert(int u,int v){
	cnt++;
	e[cnt].v=v;
	e[cnt].nxt=f[u];
	f[u]=cnt;
}
struct Q{
	int id,k;
	bool operator < (const Q& e)const{
		if(k==e.k) return id<e.id;
		return k<e.k;
	}
};

multiset<Q> h,hh;
int tson,ans;
void dfs(int u,int ff,int dp){
	dep[u]=dp;
	e[u].fa=ff;
	da[u][0]=ff;
	for(int i=1;i<=20;i++){
		da[u][i]=da[da[u][i-1]][i-1];
	}
	siz[u]=1;
	for(int i=f[u];i;i=e[i].nxt){
		int v=e[i].v;
		if(v==ff)continue;
		dfs(v,u,dp+1);
		siz[u]+=siz[v];
	}
	h.insert(Q{u,siz[u]});
//	cout<<u<<' '<<siz[u]<<'\n';
}
int lca(int u,int v){
	if(dep[u]<dep[v])swap(u,v);
	for(int i=20;i>=0;i--){
		if(dep[u]-(1<<i)>=dep[v])u=da[u][i];
	}
	if(u==v)return u;
	for(int i=20;i>=0;i--){
		if(da[u][i]==da[v][i])continue;
		u=da[u][i],v=da[v][i];
	}
	return da[u][0];
}
void rty(int sn,int u){
	if(u==0){
		h.erase(Q{t,siz[t]});
		multiset<Q>::iterator it=h.lower_bound(Q{n+1,tson});
	//	cout<<"rty"<<n+1<<' '<<tson<<' '<<(*it).id<<(*h.begin()).id<<endl;

		//cout<<"rty"<<tson<<endl;
		int rr=0;
		while(it!=h.end()){
			it++;
			rr++;
		}
		//cout<<"OK"<<rr+1<<endl;
		if(rr+1<=r)ans=1;
		else ans=0;
		h.insert(Q{t,siz[t]});
		return ;
	}
	else if(u!=t){
		int ok=n-siz[sn];
		h.erase(Q{u,siz[u]});
		h.insert(Q{u,ok});
	//	cout<<"HH"<<u<<' '<<ok<<' '<<siz[u]<<endl;
		rty(u,e[u].fa);
		h.erase(Q{u,ok});
		h.insert(Q{u,siz[u]});
	}
	else {
		tson=n-siz[sn];
		rty(u,e[u].fa);
	}
}
int book[100005],qi;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%lld%lld",&c,&n);
	for(int i=1;i<=n-1;i++){
		scanf("%lld%lld",&u,&v);
		insert(u,v);
		insert(v,u);
		book[u]++;
		book[v]++;
	}
	dfs(1,0,1);
	scanf("%lld",&m);
	if(c==2){
		while(m--){
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(s==t){
				printf("1\n");
				continue;
			}
			if(ox==0&&oy==0){
				printf("0\n");
			}
			else if(ox==1&&oy==0){
				printf("1\n");
			}
			else if(ox==0&&oy==1){
				printf("1\n");
			}
			else{
				int uu=lca(s,t);
				int gh=abs(dep[uu]-dep[s])+abs(dep[uu]-dep[t])+1;
				printf("%lld\n",gh);
			}
		}
	}
	else if(c==1){
		for(int i=1;i<=n;i++){
			if(book[i]==n-1){
				qi=i;
				break;
			}
		}
		while(m--){
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(s==t){
				printf("1\n");
				continue;
			}
			int uu=lca(s,t);
			int gh=abs(dep[uu]-dep[s])+abs(dep[uu]-dep[t])+1;

			if(r>=3){
				if(ox==0&&oy==0){
					printf("1\n");
				}
				else if(ox==1&&oy==0){
					printf("%lld\n",gh);
				}
				else if(ox==0&&oy==1){
					printf("%lld\n",gh);
				}
				else{
					printf("%lld\n",gh*gh);
				}
				continue;
			}
			if(r==1){
				if(ox==0&&oy==0){
					printf("0\n");
				}
				else if(ox==1&&oy==0){
					printf("1\n");
				}
				else if(ox==0&&oy==1){
					printf("1\n");
				}
				else{
					printf("%lld\n",gh);
				}
				continue;
			}
			if(r==2){
				if(ox==0&&oy==0){
					if(s==qi)printf("1\n");
					else if(t==qi)printf("1\n");
					else printf("0\n");
				}
				else if(ox==1&&oy==0){
					if(s==qi)printf("2\n");
					else if(t==qi)printf("2\n");
					else printf("2\n");
				}
				else if(ox==0&&oy==1){
					if(s==qi)printf("2\n");
					else if(t==qi)printf("2\n");
					else printf("2\n");
				}
				else{
					if(s==qi||t==qi)printf("4\n");
					else printf("7\n");
				}
			}
		}

	}
	else {
		while(m--){
			scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
			if(s==t){
				printf("1\n");
				continue;
			}
			tson=siz[t];
			ans=0;
			rty(0,s);
			printf("%lld\n",ans);
		}
	}
	return 0;
}