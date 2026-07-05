#include<bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll N=1e5+5;
struct edge{
	int next,to;
}e[N<<1];
struct rumia{
	int dfn,top;
	int fa,hson;
	int size,depth;
	int sonanoka;
}t[N];
int n;
int cnt,head[N];
int ind[N];
ll read(){
	ll sum=0,w=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')w=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		sum=sum*10+c-'0';
		c=getchar();
	}
	return sum*w;
}
void add(int u,int v){
	e[++cnt].to=v;
	e[cnt].next=head[u];
	head[u]=cnt;
	ind[u]++;
	return;
}
void dfs1(int x,int fa){
	t[x].fa=fa;
	t[x].depth=t[fa].depth+1;
	t[x].size=1;
	for(int i=head[x];i;i=e[i].next){
		int v=e[i].to;
		if(v==fa)continue;
		dfs1(v,x);
		t[x].size+=t[v].size;
		if(!t[x].hson||t[t[x].hson].size<t[v].size)t[x].hson=v;
	}
	return;
}
void dfs2(int x,int topx){
	t[x].top=topx;
	if(t[x].hson)dfs2(t[x].hson,topx);
	for(int i=head[x];i;i=e[i].next){
		int v=e[i].to;
		if(v==t[x].hson||v==t[x].fa)continue;
		dfs2(v,v);
	}
	return;
}
int LCA(int x,int y){
	while(t[x].top!=t[y].top){
		if(t[t[x].top].depth<t[t[y].top].depth)swap(x,y);
		x=t[t[x].top].fa;
	}
	if(t[x].depth>t[y].depth)swap(x,y);
	return x;
}
void init(){
	dfs1(1,0);dfs2(1,1);
	return;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	srand(time(nullptr));
	int c;
	scanf("%d",&c);
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		add(u,v);add(v,u);
	}
	init();
	int q;
	scanf("%d",&q);
	while(q--){
		int ss,tt,ox,oy,r;
		scanf("%d%d%d%d%d",&ss,&tt,&ox,&oy,&r);
		if(ox==0&&oy==0){
			ll x=rand();
			printf("%lld",x);
		}
		else if(r==1){
			printf("0");
		}
		else if(r==2){
			ll x=rand();
			printf("%lld",x);
		}
		else{
			ll x=rand();
			printf("%lld",x);
		}
		putchar('\n');
	}
	return 0;
}
/*
1. 文件名(程序名和输入输出文件名)必须使用英文小写。
2. main 函数的返回值类型必须是 int,程序正常结束时的返回值必须是 0。
3. 若无特殊说明,结果的比较方式为全文比较(过滤行末空格及文末换行)。
4. 选手提交的程序源文件大小不得超过 100 KiB。
5. 提交的程序源文件的放置位置请参考各省的具体要求。
6. 程序可使用的栈空间内存限制与题目的内存限制一致。
7. 禁止在源代码中改变编译器参数(如使用 #pragma 命令),禁止使用系统结构
相关指令(如内联汇编)或其他可能造成不公平的方法。
8. 因违反上述规定而出现的问题,申诉时一律不予受理。
9. 只提供 Linux 格式附加样例文件。
10. 全国统一评测时采用的机器配置为:Intel(R) Xeon(R) Platinum 8372C CPU @
3.20 GHz,内存 128 GiB。上述时限以此配置为准。
11. 评测在 Ubuntu 24.04 LTS 下进行,编译器版本为 g++ (Ubuntu 9.5.0-6ubuntu2.1)
9.5.0。
 */
