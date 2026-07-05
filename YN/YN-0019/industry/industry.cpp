#include<bits/stdc++.h>
using namespace std;
const int N=100010;
int nxt[N*2],to[N*2],head[N*2];
bool il[N],mark[N];
int fa[N],sz[N];
vector<int> so[N];
int E;
void add(int a,int b){
	E++;
	nxt[E]=head[a];
	head[a]=E;
	to[E]=b;
}
bool isleaf(int x){
	return !nxt[head[x]]&&mark[to[head[x]]];
}
void bfs1(int x){
	memset(mark,0,sizeof(mark));
	memset(il,0,sizeof(il));
	memset(fa,0,sizeof(fa));
	for(int i=1;i<=100000;i++) so[i].clear();
	queue<int> q;
	q.push(x);
	mark[x]=1;
	while(!q.empty()){
		int f=q.front();
		q.pop();
		if(isleaf(f)){
			il[f]=1;
			continue;
		}
		for(int i=head[f];i;i=nxt[i]){
			if(!mark[to[i]]){
				q.push(to[i]);
				mark[to[i]]=1;
				fa[to[i]]=f;
				so[f].push_back(to[i]);
			}
		}
	}
	return ;
}
int gs(int x){
	if(il[x]){
		sz[x]=1;
		return 1;
	}
	int ans=1;
	int len=so[x].size();
	for(int i=0;i<len;i++){
		ans+=gs(so[x][i]);
	}
	sz[x]=ans;
	return ans;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	scanf("%d",&c);
	int n;
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		int a,b;
		scanf("%d%d",&a,&b);
		add(a,b);
		add(b,a);
	}
	
	int t;
	scanf("%d",&t);
	while(t--){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		bfs1(s);
		gs(s);
		int cnt=1;
		for(int i=1;i<=n;i++){
			cnt+=sz[i]>sz[t];
		}
		if(cnt<=r){
			printf("1\n");
		}else{
			printf("0\n");
		}
	}
	return 0;
}
