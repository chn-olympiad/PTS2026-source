#include<bits/stdc++.h>
#define int long long 
using namespace std;
int c,n,du[100005],fa[100005],Rank[100005],cnt[100005],f[2005][2005],Q,Max,st[100005][25],dep[100005];
vector<int> Edge[100005];
void dfs(int x){
	for(int y:Edge[x]){
		if(y==fa[x]) continue;
		fa[y]=x,dfs(y),du[x]++;
	}
}
struct node{
	int num;
};
vector<int> va,vb;
bool operator<(node A,node B){
	int a=A.num,b=B.num; 
	va.clear(),vb.clear();
	for(int y:Edge[a]){
		if(y==fa[a]) continue;
		va.push_back(Rank[y]);
	}
	for(int y:Edge[b]){
		if(y==fa[b]) continue;
		vb.push_back(Rank[y]);
	}
	sort(va.begin(),va.end()),sort(vb.begin(),vb.end());
	return va>vb;
}
bool operator==(node A,node B){
	int a=A.num,b=B.num; 
	va.clear(),vb.clear();
	for(int y:Edge[a]){
		if(y==fa[a]) continue;
		va.push_back(Rank[y]);
	}
	for(int y:Edge[b]){
		if(y==fa[b]) continue;
		vb.push_back(Rank[y]);
	}
	sort(va.begin(),va.end()),sort(vb.begin(),vb.end());
	return va==vb;
}
priority_queue<node> q;
int calc(int x,int y){
	if(x==Max){
		if(y==Max) return 1;
		return 2;
	}
	if(x==y) return 1;
	if(y==Max) return 2;
	return 3;
}
void dfs_LCA(int x,int fa){
	for(int y:Edge[x]){
		if(y==fa) continue;
		dep[y]=dep[x]+1,st[y][0]=x;
		for(int i=1;i<=20;i++) st[y][i]=st[st[y][i-1]][i-1];
		dfs_LCA(y,x);
	}
}
int LCA(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=20;i>=0;i--)
		if(dep[st[x][i]]>dep[y])
			x=st[x][i];
	if(dep[x]!=dep[y]) x=st[x][0];
	for(int i=20;i>=0;i--)
		if(st[x][i]!=st[y][i])
			x=st[x][i],y=st[y][i];
	return x==y?x:st[x][0];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%lld%lld",&c,&n);
	for(int i=1,x,y;i<n;i++){
		scanf("%lld%lld",&x,&y);
		Edge[x].push_back(y),Edge[y].push_back(x);
	}
	if(c==1){
		scanf("%lld",&Q);
		Max=0;
		for(int i=1;i<=n;i++)
			if(Edge[i].size()>Edge[Max].size())
				Max=i;
		int S[5],T[5];
		for(int i=1,s,t,opx,opy,r,ans=0;i<=Q;i++,ans=0){
			scanf("%lld%lld%lld%lld%lld",&s,&t,&opx,&opy,&r);
			S[0]=T[0]=0;
			if(opx==0) S[++S[0]]=s;
			else S[++S[0]]=s,S[++S[0]]=t,S[++S[0]]=Max;
			if(opy==0) T[++T[0]]=t;
			else T[++T[0]]=s,T[++T[0]]=t,T[++T[0]]=Max;
			sort(S+1,S+S[0]+1),sort(T+1,T+T[0]+1);
			S[0]=unique(S+1,S+S[0]+1)-S-1,T[0]=unique(T+1,T+T[0]+1)-T-1;
			for(int i=1;i<=S[0];i++)
				for(int j=1;j<=T[0];j++)
					ans+=(calc(S[i],T[j])<=r);
			printf("%lld\n",ans);
		}
		return 0;
	}
	if(c==2){
		dep[1]=1,dfs_LCA(1,-1);
		scanf("%lld",&Q);
		for(int i=1,s,t,opx,opy,r;i<=Q;i++){
			scanf("%lld%lld%lld%lld%lld",&s,&t,&opx,&opy,&r);
			if(opx==0&&opy==0) printf("%lld\n",s==t);
			else if(opx==opy&&opx==1){
				int lca=LCA(s,t);
				printf("%lld\n",dep[s]+dep[t]-2*dep[lca]+1);
			}
			else puts("1");
		}
		return 0;
	}
	for(int rt=1;rt<=n;rt++){
		for(int i=1;i<=n;i++) fa[i]=du[i]=0;
		fa[rt]=-1,dfs(rt);
		for(int i=1;i<=n;i++){
			cnt[i]=Rank[i]=0;
			if(!du[i])
				q.push({i});
		}
		int rank_num=0,Same=1,lst=-1;
		while(!q.empty()){
			int x=q.top().num;
			q.pop();
			if(lst!=-1&&((node){x}==(node){lst})) Same++;
			else rank_num+=Same,Same=1;
			Rank[x]=rank_num;
			du[fa[x]]--;
			if(!du[fa[x]]) q.push({fa[x]});
			lst=x;
		}
		for(int i=1;i<=n;i++)
			cnt[Rank[i]]++;
		for(int i=1;i<=n;i++){
			Rank[i]=(n-Rank[i]+1-cnt[Rank[i]]+1);
			f[rt][i]=Rank[i];
		}
	}
	scanf("%lld",&Q);
	for(int i=1,s,t,opx,opy,r;i<=Q;i++){
		scanf("%lld%lld%lld%lld%lld",&s,&t,&opx,&opy,&r);
		printf("%d\n",(f[s][t]<=r));
	}
	return 0;
}
