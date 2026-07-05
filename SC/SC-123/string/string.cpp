#include<cstdio>
//#include<windows.h>
#include<algorithm>
const int N=1e6+5,K=3;
int son[N][K],link[N],len[N];
int rel[N];
int lst=1,hav=1;


void push(int c){
//	putchar('0'^c);
	int cur=++hav,p=lst;
	len[cur]=len[p]+1;
	while(p&&!son[p][c]) son[p][c]=cur,p=link[p];
	int q=son[p][c];
	if(!p) link[cur]=1;
	else if(len[q]==len[p]+1) link[cur]=q;
	else{
		int clone=++hav;
		link[clone]=link[q];
		len[clone]=len[p]+1;
		son[clone][0]=son[q][0];
		son[clone][1]=son[q][1];
		while(p&&son[p][c]==q) son[p][c]=clone,p=link[p];
		link[q]=link[cur]=clone;
	}lst=cur;
	rel[cur]=1;
	return ;
}
struct node{
	int nxt,v;
}s[N];
int p[N],slen;
void push(int u,int v){
	s[++slen]={p[u],v};
	p[u]=slen;
	return ;
}
int c,t;
int n,k;
char str[N];
int head[N],tail[N];
int hlen,tlen;

char vis[N];
int real(int x){
	if(!x||vis[x]) return rel[x];
	vis[x]=1;
	for(int i=p[x];i;i=s[i].nxt) rel[x]+=real(s[i].v);
	return rel[x];
}int siz[N];
int size(int x){
	if(!x||siz[x]) return siz[x];
	return siz[x]=rel[x]+size(son[x][0])+size(son[x][1]);
}

int get(){
	int sum=0,now=1;
	for(int i=1;i<=n;++i){
		sum+=rel[now];
		if(str[i]=='1') sum+=siz[son[now][0]];
		now=son[now][str[i]^'0'];
	}return sum;
}

int check(int x){ // 判断是否小于
//	printf("check:%d\n", x);

	for(int i=1;i<=hav;++i)
		son[i][0]=son[i][1]=link[i]=len[i]=siz[i]=rel[i]=p[i]=vis[i]=0;
	lst=hav=1,slen=0;
	for(int i=1;i<=x;++i) push(0);
	for(int i=1;i<=hlen;++i) push(head[i]);
	for(int i=1;i<=n;++i) push(str[i]^'0');
	for(int i=1;i<=tlen;++i) push(tail[i]);
	
//	puts("");

	for(int i=2;i<=hav;++i) push(link[i],i);
	real(1),rel[1]=0,size(1);
	
//	for(int i=1;i<=hav;++i){
//		printf("%d:%d %d [%d] (%d,%d)\n", i, son[i][0], son[i][1], link[i], siz[i], rel[i]);
//	}Sleep(1000);
//	printf("GT:%d\n", get());
	return get();
}

int ans[N],allen,answ;
void use(){
//	for(int i=1;i<=hlen;++i) printf("%d", head[i]);
//	putchar(':');
//	for(int i=1;i<=tlen;++i) printf("%d", tail[i]);
//	puts("");
	int l=0,r=answ-hlen-tlen;
	while(l<r){
		int mid=(l+r)>>1;
		if(check(mid)<k) l=mid+1;
		else r=mid;
	}
	if(check(l)==k){
		answ=l+hlen+tlen,allen=0;
		for(int i=1;i<=l;++i) ans[++allen]=0;
		for(int i=1;i<=hlen;++i) ans[++allen]=head[i];
		for(int i=1;i<=n;++i) ans[++allen]=str[i]^'0';
		for(int i=1;i<=tlen;++i) ans[++allen]=tail[i];
	}
	return ;
}
void dfsh(int x){
	use();
	if(x!=6){
		++hlen;
		head[hlen]=0;
		dfsh(x+1);
		head[hlen]=1;
		dfsh(x+1);
		--hlen;
	}return ;
}void dfst(int x){
	dfsh(1);
	if(x!=8){
		++tlen;
		tail[tlen]=0;
		dfst(x+1);
		tail[tlen]=1;
		dfst(x+1);
		--tlen;
	}return ;
} 
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d", &c, &t);
	while(t--){
		scanf("%d%d", &n, &k);
		scanf("%s", str+1);
		answ=k*2;
		dfst(1);
		if(answ==k*2) puts("Impossible");
		else{
			for(int i=1;i<=allen;++i) printf("%d", ans[i]);
			puts("");
		}
	}
	return 0;
}