#include<bits/stdc++.h>
using namespace std;
struct segt{
	int data[400100],tag[400100];
	inline void pushdown(int now,int lft,int mid,int rgt){
		if(tag[now]){
			data[now<<1]+=(mid-lft+1)*tag[now];
			tag[now<<1]+=tag[now];
			data[now<<1|1]+=(rgt-mid)*tag[now];
			tag[now<<1|1]+=tag[now];
			tag[now]=0;
		}
	}
	void add(int now,int lft,int rgt,int ll,int rr,int dt){
		// cout<<lft<<" "<<rgt<<"  "<<ll<<" "<<rr<<endl;
		if(ll<=lft&&rgt<=rr){
			data[now]+=(rgt-lft+1)*dt;
			tag[now]+=dt;
			return;
		}
		int mid=(lft+rgt)>>1;
		pushdown(now,lft,mid,rgt);
		if(ll<=mid)
		add(now<<1,lft,mid,ll,rr,dt);
		if(rr>mid)
		add(now<<1|1,mid+1,rgt,ll,rr,dt);
		data[now]=data[now<<1]+data[now<<1|1];
	}
	int query(int now,int lft,int rgt,int ll,int rr){
		if(ll<=lft&&rgt<=rr){
			return data[now];
		}
		int mid=(lft+rgt)>>1,rtr=0;
		pushdown(now,lft,mid,rgt);
		if(ll<=mid)
		rtr=query(now<<1,lft,mid,ll,rr);
		if(rr>mid)
		rtr+=query(now<<1|1,mid+1,rgt,ll,rr);
		return rtr;
	}
}tree;
bool vis[100100];
int cs,n,q;
int dfncnt,fa[100100],dfn[100100],dep[100100],size[100100],hson[100100],top[100100],val[2010];
string data[2010];
vector<int> eg[100100],v1,v2;
void pre(int x,int y){
	fa[x]=y;
	dep[x]=dep[y]+1;
	size[x]=1;
	int maxn=0;
	for(auto i:eg[x]){
		if(i^y){
			pre(i,x);
			if(size[i]>maxn){
				hson[x]=i;
				maxn=size[i];
			}
			size[x]+=size[i];
		}
	}
}
void pdfs(int x,int y){
	++dfncnt;
	dfn[x]=dfncnt;
	top[x]=y;
	if(!hson[x])
	return;
	pdfs(hson[x],y);
	for(auto i:eg[x]){
		if((i^hson[x])&&(i^fa[x])){
			pdfs(i,i);
		}
	}
}
inline void sub1(){
	int ta,tb,tta,ttb,rt;
	scanf("%d%d",&ta,&tb);
	vis[ta]=1;
	vis[tb]=1;
	rt=ta;
	for(int i=2;i<n;++i){
		scanf("%d%d",&ta,&tb);
		if(vis[ta])
		rt=ta;
		else
		rt=tb;
	}
	scanf("%d",&q);
	int tc,td,te;
	for(;q;--q){
		scanf("%d%d%d%d%d",&ta,&tb,&tc,&td,&te);
		v1.clear();
		v1.emplace_back(ta);
		if(tc){
			if(ta^tb){
				v1.emplace_back(tb);
				if(ta!=rt&&tb!=rt)
				v1.emplace_back(rt);
			}
		}
		v2.clear();
		v2.emplace_back(tb);
		if(td){
			if(ta^tb){
				v2.emplace_back(ta);
				if(ta!=rt&&tb!=rt)
				v2.emplace_back(rt);
			}
		}
		int rtr=0;
		for(auto i:v1){
			for(auto j:v2){
				// cout<<i<<" "<<j<<endl;
				if(j==i){
					++rtr;
					continue;
				}
				if(i^rt){
					if(j==rt&&te>1)
					++rtr;
					if(j!=rt&&te>2){
						++rtr;
					}
				}else if(te>1){
					++rtr;
				}
			}
		}
		printf("%d\n",rtr);
	}
}
inline void add(int x,int y,int z){
	for(;top[x]^top[y];){
		// cout<<x<<" "<<y<<endl;
		if(dep[top[x]]<dep[top[y]])
		swap(x,y);
		tree.add(1,1,n,dfn[top[x]],dfn[x],z);
		x=fa[top[x]];
	}
	// cout<<x<<"-"<<y<<endl<<endl;
	if(dfn[x]>dfn[y])
	swap(x,y);
	tree.add(1,1,n,dfn[x],dfn[y],z);
}
inline void sub2(){
	pre(1,0);
	pdfs(1,1);
	int ta,tb,tc,td,te;
	for(;q;--q){
		scanf("%d%d%d%d%d",&ta,&tb,&tc,&td,&te);
		int ttb=ta;
		if(tc)
		ttb=tb;
		add(ta,ttb,1);
		tc=tb;
		if(td){
			td=ta;
		}else{
			td=tb;
		}
		int rtr=0;
		// cout<<dfn[ta]<<endl;
		for(;top[tc]^top[td];){
			if(dep[top[tc]]<dep[top[td]]){
				swap(tc,td);
			}
			// cout<<tc<<" "<<td<<"  "<<dfn[tc]<<" "<<dfn[td]<<endl;
			rtr+=tree.query(1,1,n,dfn[top[tc]],dfn[tc]);
			// cout<<rtr<<endl;
			tc=fa[top[tc]];
		}
		if(dfn[tc]>dfn[td])
		swap(tc,td);
		// cout<<rtr<<"  "<<dfn[tc]<<" "<<dfn[td]<<endl;
		rtr+=tree.query(1,1,n,dfn[tc],dfn[td]);
		printf("%d\n",rtr);
		add(ta,ttb,-1);
	}
}
inline bool cmp(string& x,string& y){
	int tem=min(x.size(),y.size());
	for(int i=0;i<tem;++i){
		if(x[i]!=y[i])
		return x[i]<y[i];
	}
	return x.size()<y.size();
}
void dfs(int x,int y){
	vector<string> tv;
	for(auto i:eg[x]){
		if(i^y){
			dfs(i,x);
			tv.emplace_back(data[i]);
		}
	}
	sort(tv.begin(),tv.end(),cmp);
	data[x]="(";
	for(auto i:tv){
		data[x]+=i;
	}
	data[x]+=")";
	// cout<<x<<" "<<data[x]<<endl;
}
// inline void sub(){
// 	int ta,tb,tc,td,te;
// 	for(;q;--q){
// 		scanf("%d%d%d%d%d",&ta,&tb,&tc,&td,&te);
// 	}
// }
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&cs,&n);
	if(cs==1){
		sub1();
		return 0;
	}
	int ta,tb;
	for(int i=1;i<n;++i){
		scanf("%d%d",&ta,&tb);
		eg[ta].emplace_back(tb);
		eg[tb].emplace_back(ta);
	}
	scanf("%d",&q);
	if(cs==2){
		sub2();
		return 0;
	}
	// if(cs==3||cs==4){
	// 	sub();
	// 	return 0;
	// }
	int tc,td,te;
	for(;q;--q){
		scanf("%d%d%d%d%d",&ta,&tb,&tc,&td,&te);
		for(int i=1;i<=n;++i){
			data[i].clear();
		}
		dfs(ta,0);
		for(int i=1;i<=n;++i){
			val[i]=i;
		}
		sort(val+1,val+n+1,[](int x,int y){return cmp(data[x],data[y]);});
		for(int i=1,j=1;i<=n;++i){
			if(i!=1&&data[val[i-1]]!=data[val[i]]){
				j=i;
			}
			if(val[i]==tb){
				if(j<=te){
					printf("1\n");
				}else{
					printf("0\n");
				}
				break;
			}
		}
	}
	return 0;
}