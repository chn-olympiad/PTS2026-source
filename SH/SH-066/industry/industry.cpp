#include<bits/stdc++.h>
using namespace std;
const int N=100009;
const int M=2009;
int root,c,n,u1,v1,u,v,m,s,t,ox,oy,r,f[N],a[N],ans,is_leaf[N],top[N],x[M][M],tmp1[N],tmp2[N],X[N],Y[N],top1,top2;
vector<int> to[N];
int is_equal(int xx,int yy){
	if(f[xx]>f[yy]) return -1;
	else if(f[xx]==f[yy]) return 0;
	else return 1;
}
bool cmp(int xx,int yy){
	if(f[xx]>f[yy]) return 1;
	else return 0;
}
void dfs(int u,int fa){
	f[u]=0;
	if(to[u].size()==1&&u!=s){
		f[u]=1;
		is_leaf[u]=1;
		return;
	}
	for(int i=0;i<to[u].size();i++){
		int v=to[u][i];
		if(v==fa) continue;
		dfs(v,u);
		f[u]+=f[v];
	}
	f[u]+=10000;
}
bool query(int rt,int node){
	int res=0;
	if(rt==root){
		if(node==root) res=1;
		else res=2;
	}
	else{
		if(node==rt) res=1;
		else if(node==root) res=2;
		else res=3;
	}
	return res<=r;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	scanf("%d",&n);
	if(c==1){
		root=0;
		scanf("%d %d",&u1,&v1);
		to[u1].push_back(v1);
		to[v1].push_back(u1);
		for(int i=1;i<=n-2;i++){
			scanf("%d %d",&u,&v);
			to[u].push_back(v);
			to[v].push_back(u);
			if(u==u1||u==v1) root=u;
			if(v==v1||v==u1) root=v;
		}
		scanf("%d",&m);
		for(int k=1;k<=m;k++){
			ans=0;
			scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
			top1=0;
			top2=0;
			if(ox==0){
				X[++top1]=s;
				//cout<<"111"<<endl;
			}
			else{
				if(s==t){
					//cout<<"222"<<endl;
				}
				else if(s==root||t==root){
					X[++top1]=s;
					X[++top1]=t;
					//cout<<"333"<<endl;
				}
				else{
					X[++top1]=s;
					X[++top1]=t;
					X[++top1]=root;
					//cout<<"444"<<endl;
				}
			}
			if(oy==0) Y[++top2]=t;
			else{
				if(s==t) Y[++top2]=s;
				else if(s==root||t==root){
					Y[++top2]=s;
					Y[++top2]=t;
				}
				else{
					Y[++top2]=s;
					Y[++top2]=t;
					Y[++top2]=root;
				}
			}
			for(int i=1;i<=top1;i++)
				for(int j=1;j<=top2;j++)
					ans+=query(X[i],Y[j]);
			//cout<<top1<<" "<<top2<<endl;
			printf("%d\n",ans);
		}
		return 0;
	}
	for(int i=1;i<=n-1;i++){
		scanf("%d %d",&u,&v);
		to[u].push_back(v);
		to[v].push_back(u);
	}
	scanf("%d",&m);
	for(int k=1;k<=m;k++){
		scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
		for(int i=1;i<=n;i++) is_leaf[i]=0;
		for(int i=1;i<=n;i++) top[i]=0;
		dfs(s,0);
		//cout<<"dfs_f"<<endl;
		//for(int i=1;i<=n;i++) cout<<i<<" "<<f[i]<<endl;
		for(int i=1;i<=n;i++) a[i]=i;
		sort(a+1,a+n+1,cmp);
		//cout<<"rank"<<endl;
		//for(int i=1;i<=n;i++) cout<<a[i]<<" ";
		//cout<<endl;
		int rank=0,rank_tag=0;;
		for(int i=1;i<=n;i++){
			if(is_equal(a[i],a[i-1])!=0) rank++;
			if(a[i]==t) rank_tag=rank;
		}
		//cout<<"rank_tag"<<endl;
		//cout<<rank_tag<<" "<<rank<<endl;
		if(rank_tag<=r) ans=1;
		else ans=0;
		printf("%d\n",ans);
	}
	return 0;
}
