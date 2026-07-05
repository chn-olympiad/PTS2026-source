#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define maxn 200010
ll n,c,head[maxn],nxt[maxn],to[maxn],tot;
ll dep[maxn],fac[maxn][21],a,b;
ll s,t,ox,oy,r,m;
void add(ll s,ll e){
	to[++tot]=e;
	nxt[tot]=head[s];
	head[s]=tot;
	return;
}
void dfs(ll u,ll Fa){
	fac[u][0]=Fa,dep[u]=dep[Fa]+1;
	for(int i=1;i<=20;i++) fac[u][i]=fac[fac[u][i-1]][i-1];
	for(int i=head[u];i;i=nxt[i]){
		if(to[i]==Fa) continue;
		dfs(to[i],u);
	}
	return;
}
ll lca(ll a,ll b){
	if(dep[a]<dep[b]) swap(a,b);
	for(int i=20;~i;i--){
		if(dep[fac[a][i]]>dep[b]) a=fac[a][i];
	}
	if(dep[a]>dep[b]) a=fac[a][0];
	if(a==b) return a;
	for(int i=20;~i;i--){
		if(fac[a][i]!=fac[b][i]) a=fac[a][i],b=fac[b][i];
	}		
	return fac[a][0];
}
ll dis(ll a,ll b){
	return dep[a]+dep[b]-2*dep[lca(a,b)];
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>a>>b;
		add(a,b);
		add(b,a);
	}
	cin>>m;
	if(c==1){
		dfs(1,0);
		ll flag=0,rt=0;
		for(int i=2;i<=n;i++){
			if(dep[i]==2){
				if(!rt) rt=i;
				else{
					flag=1;
					break;
				}
			}
		}
		if(flag) rt=1;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			ll ans=0;
			if(r==1){
				ll num=dis(s,t)+1,ans=0;
				if(!ox&&!oy){
					if(s==t) cout<<"1\n";
					else cout<<"0\n";
				}
				else if(ox&&oy) cout<<num<<'\n';
				else cout<<"1\n";
			}
			else if(r==2){
				if(!ox&&!oy){
					if(s!=rt&&t!=rt&&s!=t) cout<<"0\n";
					else cout<<"1\n";
				}
				else if(ox&&oy){
					if(s==t) cout<<"1\n";
					else if(s!=rt&&t!=rt) cout<<"7\n";
					else cout<<"4\n";
				}
				else{
					if(s==t) cout<<"1\n";
					else cout<<"2\n";
				}
			}
			else{
				ll num=dis(s,t)+1,ans=1;
				if(ox) ans*=num;
				if(oy) ans*=num;
				cout<<ans<<'\n'; 
			}
		}
		return 0;
	}
	if(c==2){
		dfs(1,0);
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			ll num=dis(s,t)+1,ans=0;
			if(!ox&&!oy){
				if(s==t) cout<<"1\n";
				else cout<<"0\n";
			}
			else if(ox&&oy) cout<<num<<'\n';
			else cout<<"1\n";
		}
		return 0;
	}
	if(c==3||c==4){
		dfs(1,0);
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			ll num=dis(s,t);
			if(num<=1) cout<<"1\n";
			else cout<<"0\n";
		}
		return 0;
	} 
	return 0;
}
/*
手写了一个检查程序喵（忘了windows自带的咋用了）
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define maxn 200010
ll a[maxn],b[maxn];
int main(){
	freopen("a.txt","r",stdin);
	ll tot=0;
	while(1){
		ll c;
		cin>>c;
		if(c>10) break;
		a[++tot]=c;
	}
	for(int i=1;i<=tot;i++) cin>>b[i];
	ll flag=1;
	for(int i=1;i<=tot;i++){
		if(a[i]!=b[i]) cout<<"id: "<<i<<"ans: "<<b[i]<<"wa: "<<a[i]<<'\n';
	}
	if(flag) cout<<"good";
	return 0;
} 
居然延长了15min吗？
那就写会东西吧
喵的，一想到等会就要去学校就难过
还有为啥省选就出交互题呀
喵的之前一道都没做过
关键出就出吧，还特喵出两道
出两道就出两道吧，还特喵在一天出
但凡分开出昨天都回去看一下
喵喵喵的，喵呜~~
在一天出就在一天出吧，还出在了第一题
一口气把所有buff叠满了喵的
不理解，真的不理解
唉，感觉我来省选好像就是来玩的喵
主要再不来也来不了了喵
为啥还有10min呀
感觉没啥废话可以写了喵
要不唱个歌吧喵
喵喵喵~喵喵喵~~
喵儿~喵~喵~喵~~
喵喵喵喵~喵喵喵~
喵喵喵喵~喵~喵~~ 
emm
还有8min喵
行吧喵
兴许也就要AFO了喵
话说应该不会有人看这些东西吧喵~
算了，在去检查一遍喵
。。。。。。
已严肃检查代码
还有5min
准备收拾东西了喵
唉，xxnl喵
也不知道gjsshd喵
就这样吧
该提交了
到时候还要qtbm呢喵
（有点好奇之后的我能不能看懂我刚刚写了啥）
（留个提示：拼音缩写喵）
好了
结束了----- 
*/ 
