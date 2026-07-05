#include<bits/stdc++.h>
#define int long long 
#define qwq ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
#define pii pair<int,int>
using namespace std;
const int N=1e5+10;
int c,n,T;
vector<int> a[N];
void juhua(){
	if(n==2){
		int u,v;
		cin>>u>>v;
		cin>>T;
		while(T--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)cout<<"1\n";
			else{
				if(ox==1&&oy==1)cout<<"4\n";
				else if(ox==0&&oy==0)cout<<"1\n";
				else cout<<"2\n";
			}
		}
		return;
	}
	int u1,u2,v1,v2;
	cin>>u1>>v1>>u2>>v2;
	int rt=0;
	if(u1==u2||u1==v2)rt=u1;
	else rt=v1;
	for(int i=3;i<n;i++){
		int u,v;
		cin>>u>>v;
	}
	cin>>T;
	while(T--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==1&&oy==1){
			if(s==t){
				cout<<"1\n";
				continue;
			}
			if(s==rt||t==rt){
				if(r==1)cout<<"2\n";
				else cout<<"4\n";
				continue;
			}
			else{
				if(r==1)cout<<"3\n";
				else if(r==2)cout<<"7\n";
				else cout<<"9\n";
				continue;
			}
		}
		if(ox==0&&oy==0){
			if(s==t)cout<<"1\n";
			else{
				if(s==rt||t==rt){
					if(r==1)cout<<"0\n";
					else cout<<"1\n";
				}
				else{
					if(r<3)cout<<"0\n";
					else cout<<"1\n";
				}
			}
			continue;
		}
		if(ox==0){
			if(t==s){
				cout<<"1\n";
				continue;
			}
			if(s==rt||t==rt){
				if(r==1)cout<<"1\n";
				else cout<<"2\n";
				continue;
			}
			if(r==1)cout<<"1\n";
			else if(r==2)cout<<"2\n";
			else cout<<"3\n";
			continue;
		}
		if(oy==0){
			if(s==t){
				cout<<"1\n";
				continue;
			}
			if(t==rt||s==rt){
				if(r==1)cout<<"1\n";
				else cout<<"2\n";
				continue;
			}
			if(r==1)cout<<"1\n";
			else if(r==2)cout<<"2\n";
			else cout<<"3\n";
		}
	}
}
int top[N],f[N],sz[N],son[N],dep[N];
void dfs1(int x,int fa){
	dep[x]=dep[fa]+1;
	sz[x]=1;
	f[x]=fa;
	for(int i:a[x]){
		if(i==fa)continue;
		dfs1(i,x);
		sz[x]+=sz[i];
		if(sz[son[x]]<sz[i])son[x]=i;
	}
}
void dfs2(int x,int tp){
	top[x]=tp;
	if(son[x])dfs2(son[x],tp);
	for(int i:a[x]){
		if(i==f[x]||i==son[x])continue;
		dfs2(i,i);
	}
}
int lca(int x,int y){
	while(top[x]!=top[y]){
		if(dep[top[x]]<dep[top[y]])swap(x,y);
		x=f[top[x]];
	}
	return dep[x]>dep[y]?y:x;
}
void xiaor(){
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		a[u].push_back(v);
		a[v].push_back(u);
	}
	dfs1(1,0);
	dfs2(1,1);
	cin>>T;
	while(T--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(s==t){
			cout<<"1\n";
			continue;
		}
		if(ox==1&&oy==1){
			int LCA=lca(s,t);
			cout<<dep[s]+dep[t]-2*dep[LCA]+1<<"\n";
		}
		else{
			cout<<ox+oy<<"\n";
		}
	}
}
signed main(){
	qwq;
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	if(c==1||n==2){
		juhua();
		return 0;
	}
	if(c==2){
		xiaor();
		return 0;
	}
	return 0;
}
/*
Write for AFO   ----HKW0202（luogu uid：463846，QQ（LA）：河里游的海豚）
It was my last year of OI life,I feel so complex.
I started to learn C++ when I was little(maybe grade 3)
But I gave up soon in grade 7.Why?I don't know!
When grade 9,I was sellected by FZSZ and then chose OI again.
During that days,I feel nervous,because my OI skill wasn't very good,only got 75pts in the CSP-S2023 without taking part in the NOIP2023.
"Will I get any achievement by doing this?"I asked myself.
All right!It is said that"走一步看一步（我才发现有中文输入法）"
高一的时候，停课训练了两个月左右，拿到了CSP-S2024和NOIP2024的省一等奖，很开心阿。
说不定有希望进入省队呢？当时的我立刻否决了——橡皮吃呢。
哎，最终还得是回到文化课，因为在NOIP2025获得了及其糟糕的成绩，破防了一整个月qwq
其实那时候就已经AFO 了吧，省选相当于裸考，考个100+pts得了。
学OI还是很令人心情愉悦的（相比于其他学科竞赛而言）
最大的压力目前来源于高考，得开始好好学文化课了。
补上前面欠的游记。
* 
* 
* 
2025FJ信息会考游记
作为第一批考的班级，我是一点也不紧张。
选择题忘了，操作题忘了，反正都很简单。
考前在机房三逛了一会儿洛谷，体会了一把OI 教练模拟器，
完全没有高二该有的紧张感。
恩，没啥好说的，就这样吧。


2026联合省选游记
一大早就到了stuff（SDFZ）门口，打车打到车牌号6666?高贵车牌号。
看看T1 数学题？树论？
好像会
10：50 会个但，下一题
12：10 45pts，下一题
12：20 4pts，吃饭
13：00 T1 12pts 继续吃

Day2
还没开题就听到了别人奇怪的声音。
我去！交互题？什么玩意儿，省选还考交互题啊！
选手不需要也不应该实现main函数。
用了半个小时理解要干嘛，T1好像不难？虽然我不会证明，给自己（0，100）分，大阳历也就用了60次。
T2 不会
T3 写了两K代码发现只有8pts 破防，吃饭。
随机大法好！T2获得若干pts。
没事干了，写写AFO感言吧。






*/
