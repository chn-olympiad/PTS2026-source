#include<bits/stdc++.h>
#include<bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;
//将字典序<s的串丢进Trie中
//建acam
//但是这个Trie不是完整的，因为以第二类严格<s的串作前缀的串也会严格<s
//设f[u][i][j][0/1]表示u位置已经有i个子串<s，第二类严格<s的串已经有j个，是否出现s的最短长度
typedef long long ll;
const int N=210;
int tid,T,n,k,tot,ch[N][2],ty[N],cnt[N],cnt2[N],fail[N];
char s[N];
queue<int> q;
struct node{
	int u,c,c2,fl,stp;
	unsigned short get(){
		return c*tot+u-1;
	}
}e;
gp_hash_table<unsigned short,bool> vis[2][2005];
gp_hash_table<unsigned short,short> pre[2][2005];
queue<node> q1;
void build(){
	ch[0][0]=ch[0][1]=1;
	q.push(1);
	while(!q.empty()){
		int u=q.front();q.pop();
		for(int i=0;i<2;i++)
			if(ch[u][i])fail[ch[u][i]]=ch[fail[u]][i],q.push(ch[u][i]);
				else ch[u][i]=ch[fail[u]][i];
		if(u>1)cnt[u]=cnt[fail[u]]+(ty[u]!=3);
		cnt2[u]=cnt2[fail[u]]+(ty[u]==2);
	}
}
void init(){
	for(int i=0;i<=tot;i++)fail[i]=ty[i]=cnt[i]=cnt2[i]=ch[i][0]=ch[i][1]=0;
	tot=1;
	scanf("%d%d",&n,&k);
	scanf("%s",s+1);
	int rt=1;
	for(int i=1;i<=n;i++){
		if(s[i]=='1'){
			ch[rt][0]=++tot;
			ty[tot]=2;//第二类
		}
		ch[rt][s[i]-'0']=++tot;
		rt=ch[rt][s[i]-'0'];
		if(i<n)ty[rt]=1;else ty[rt]=3;
	}
	build();
}
void print(node nd){
	if(!nd.stp)return;
	int pr=pre[nd.fl][nd.c2][nd.get()];
	node prev;
	prev.c2=nd.c2-cnt2[nd.u];
	prev.c=nd.c-prev.c2-cnt[nd.u];
	prev.u=pr>>1;prev.fl=pr&1;
	prev.stp=nd.stp-1;
	print(prev);
	if(ch[prev.u][0]==nd.u)putchar('0');
		else putchar('1');
}
void work(){
	for(int i=0;i<=k;i++){
		vis[0][i].clear();vis[1][i].clear();
		pre[0][i].clear();pre[1][i].clear();
	}
	while(!q1.empty())q1.pop();
	q1.push(e);vis[e.fl][e.c2][e.get()]=1;
	while(!q1.empty()){
		node nd=q1.front();q1.pop();
		int u=nd.u,i=nd.c,j=nd.c2,o=nd.fl,stp=nd.stp;
		for(int x=0;x<2;x++){
			node nxt={ch[u][x],i+j+cnt[ch[u][x]],j+cnt2[ch[u][x]],o|(ty[ch[u][x]]==3),stp+1};
			if(nxt.c==k&&nxt.fl){pre[nxt.fl][nxt.c2][nxt.get()]=u<<1|o;print(nxt);puts("");return;}
			if(nxt.c<k&&vis[nxt.fl][nxt.c2].find(nxt.get())==vis[nxt.fl][nxt.c2].end())vis[nxt.fl][nxt.c2][nxt.get()]=1,pre[nxt.fl][nxt.c2][nxt.get()]=u<<1|o,q1.push(nxt);
		}
	}
	puts("Impossible");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	e={1,0,0,0,0};
	scanf("%d%d",&tid,&T);
	while(T--){
		init();
		work();
	}
}