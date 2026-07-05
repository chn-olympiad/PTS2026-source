#include<bits/stdc++.h>
using namespace std;
using ll = long long; 
using pii = pair<ll,ll>;
const ll mod = 1000000000 + 9;
int cases,n,q;
vector<int>e[500050];
struct Node{
	int siz,dep,pre;
	int son,top,val,cval;
	void init(int x){siz=1,dep=0,pre=x,son=-1,top=-1;}
	Node(){init(1);}
}node[500050];
void DFS1(int x,int pre){
	node[x].pre=pre;
	node[x].dep=node[pre].dep+1;
	node[x].val=1,node[x].cval=0;
	for(auto i:e[x]){
		if(i==pre)continue;
		DFS1(i,x);
		node[x].siz+=node[i].siz;
		if(node[i].val+1>=node[x].val)node[x].cval=node[x].val;
		node[x].val=max(node[x].val,node[i].val+1);
		if(node[x].son==-1)node[x].son=i;
		else if(node[node[x].son].siz<node[i].siz)node[x].son=i;
	}
}
void DFS2(int x,int top){
	node[x].top=top;
	if(node[x].son!=-1)DFS2(node[x].son,top);
	for(auto i:e[x]){
		if(i==node[x].pre)continue;
		if(i==node[x].son)continue;
		DFS2(i,i);
	}
}
int LCA(int x,int y){
	while(node[x].top!=node[y].top){
		int topx=node[x].top,topy=node[y].top;
		if(node[topx].dep>node[topy].dep)x=node[topx].pre;
		else y=node[topy].pre;
	}
	return node[x].dep>node[y].dep?y:x;
}
ll s[100010<<2],laz[100010<<2];
#define ls p<<1
#define rs p<<1|1
void pushup(int p){
	s[p]=s[ls]+s[rs];
}

ll d[100010];
map<pii,bool>mp;
bool cmpp(int x,int y){
	for(auto i:e[x]){
		if(i==node[x].pre)continue;
		
	}
}
ll calc(int x){
	d[x]=1;
	for(auto i:e[x]){
		if(i==node[x].pre)continue;
		calc(i);
		d[x]=d[x]*(d[i]+1)%mod;
	}
	for(auto i:e[x]){
		mp[{d[x],d[i]}]=1,mp[{d[i],d[x]}]=0;
	}
	sort(e[x].begin(),e[x].end());
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&cases,&n);
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	int rt=1;
	if(cases==1){
		for(int i=1;i<=n;i++){
			if(e[i].size()>2)rt=i;
		}
	}
	scanf("%d",&q);
	DFS1(rt,rt);
	DFS2(rt,rt);
	while(q--){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(cases==2){
			ll ans=0;
			if(ox==0&&oy==0){
				ans=(s==t);
			}else if((ox==0&&oy==1)||(ox==1&&oy==0)){
				ans=1;
			}else{
				ans=node[s].dep+node[t].dep-2*node[LCA(s,t)].dep+1;
			}
			cout<<ans<<"\n";
			continue;
		}
		if(ox==0&&oy==0){
			if(cases>=3&&cases<=4){//r==2
				ll ans=0; 
				if(node[s].pre==t||node[t].pre==s){
					
				}
				else ans=0;
				cout<<ans<<"\n";
				continue;
			}else{
				
			}
		}
	}
	return 0;
}
