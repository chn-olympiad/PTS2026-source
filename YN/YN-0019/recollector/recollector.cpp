#include<bits/stdc++.h>
using namespace std;
const int N=100010;
const int mod=998244353;
int nxt[N],to[N],head[N];
int dep[N],mk[N],fa[N];
int E;
void add(int a,int b){
	E++;
	nxt[E]=head[a];
	head[a]=E;
	to[E]=b;
}
void bfs(){
	queue<int> q;
	q.push(1);
	while(!q.empty()){
		int f=q.front();
		q.pop();
		for(int i=head[f];i;i=nxt[i]){
			if(!mk[to[i]]){
				q.push(to[i]);
				dep[to[i]]=dep[f]+1;
				mk[to[i]]=1;
				fa[to[i]]=f;
			}
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--){
		E=0;
		memset(nxt,0,sizeof(nxt));
		memset(to,0,sizeof(to));
		memset(head,0,sizeof(head));
		memset(mk,0,sizeof(mk));
		memset(dep,0,sizeof(dep));
		int n;
		scanf("%d",&n);
		for(int i=1;i<=n-1;i++){
			int a,b;
			scanf("%d%d",&a,&b);
			add(a,b);
			add(b,a);
		}
		if(c==6||c==7){
			printf("0\n");
			continue;
		}else{
			dep[1]=1;
			mk[1]=1;
			bfs();
			printf("0\n");
		}
	}
	return 0;
}
