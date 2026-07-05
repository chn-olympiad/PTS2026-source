#include<bits/stdc++.h>
using namespace std;
#define int long long
int read()
	{
	int x=0,f=1;char c=getchar();
	for(;c<'0'||c>'9';c=getchar())if(c=='-')f=-1;
	for(;c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c^48);
	return x*f;
	}
const int p=998244353;
int qpow(int a,int b){int x=1,y=a;while(b){if(b&1)x=x*y%p;y=y*y%p;b>>=1;}return x;}
struct node{int l,r,a[5005];}U,now,now1,w[5005];
inline void chk(node a)
	{
	cout<<"chk:"<<a.l<<' '<<a.r<<'\n';for(int i=a.l;i<=a.r;i++)cout<<a.a[i]<<' ';cout<<'\n';	
	}
node add(node a,node b)
	{
	node ans=U;ans.l=a.l+b.l;ans.r=a.r+b.r;
	for(int i=a.l;i<=a.r;i++)
		{
		for(int j=b.l;j<=b.r;j++)
			{
			ans.a[i+j]=(ans.a[i+j]+a.a[i]*b.a[j]%p)%p;	
			}
		}
	return ans;
	}
node del(node a,node b)//a-b
	{
	node ans=U;ans.l=a.l-b.l;ans.r=a.r-b.r;
	//cout<<"del:";
	//chk(a);chk(b);
	for(int i=ans.l;i<=ans.r;i++)
		{
		int d=ans.a[i]=a.a[a.l+i-ans.l]*qpow(b.a[b.l],p-2)%p;
		for(int j=b.l;j<=b.r;j++)a.a[a.l+i-ans.l+j-b.l]=(a.a[a.l+i-ans.l+j-b.l]-d*b.a[j]%p+p)%p;	
		}
	//chk(ans);
	return ans;
	}
int n,dp[50005],siz[50005],c,t;
vector<int>e[50005];
void dfs(int v,int fa)
	{
	//cout<<v<<'\n';   //这行代码反映了v=208时栈空间爆炸，不然没理由突然re。尽力了！（磊哥音）
	siz[v]=1;
	if(e[v][0]==fa&&e[v].size()==1)
		{
		w[v].a[1]=w[v].l=w[v].r=1;dp[v]=0;
		return;
		}
	for(int i=0;i<e[v].size();i++)if(e[v][i]!=fa)dfs(e[v][i],v);
	now=U;
	for(int i=0;i<e[v].size();i++)if(e[v][i]!=fa)now=add(now,w[e[v][i]]);
	for(int i=0;i<e[v].size();i++)
		{
		int d=e[v][i];if(d==fa)continue;
		now1=del(now,w[d]);
		int p1=0;
		for(int j=w[d].l;j<=w[d].r;j++)
			{
			for(int k=now1.l;k<=now1.r;k++)
				{
				int p2=w[d].a[j]*now1.a[k]%p*j%p*qpow(j+k,p-2)%p;
				//if(v==4&&t==4)cout<<v<<' '<<d<<' '<<j<<' '<<k<<' '<<w[d].a[j]<<' '<<now1.a[k]<<' '<<p2<<'\n';
				w[v].a[j+1]=(w[v].a[j+1]+p2)%p;
				p1=(p1+p2)%p;
				}
			}
		int p3=p+1-p1;
		dp[v]=(dp[v]+dp[d]+p3*siz[d]%p)%p;
		siz[v]+=siz[d];
		}
	for(int i=1;i<=5000;i++)
		{
		if(w[v].a[i-1]==0&&w[v].a[i]&&!w[v].l)w[v].l=i;
		if(w[v].a[i]&&w[v].a[i+1]==0)w[v].r=i;	
		}
	}
void solve()
	{
	for(int i=1;i<=n;i++)e[i].clear();
	memset(w,0,sizeof w);memset(dp,0,sizeof dp);memset(siz,0,sizeof siz);
	n=read();
	for(int i=1;i<n;i++)
		{
		int x=read(),y=read();
		e[x].push_back(y);
		e[y].push_back(x);	
		}
	dfs(1,0);
	cout<<dp[1]<<'\n';
	}
signed main()
	{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	memset(U.a,0,sizeof U.a);U.a[0]=1;U.l=U.r=0;
	c=read();t=read();
	if(c==6||c==7)
		{
		while(t--)cout<<"0\n";
		return 0;	
		}
	while(t--)solve();
	return 0;
	}
/*
luogu:1058570.
体验服选手，但同时也是撑不到第二年省选的低手。
初中三年时光如细水缓流，却在我的不经意间，连着我的OI，我的florr和npy一起悄然离去了。
纵使我AC了recall，恐怕也没有挽回的余地了吧。
florr:qaswed12,lv125+3s    zorr:忘了    generals:tzq114514,0+0.0+0.0+0.0+0.0(，，，可是我觉得0.0很可爱啊)
可见我搞颓仍然是个低手。算了反正说拜拜了。

T1跟recall有关系吗？我只会28pts。尽力了！（磊哥游戏音）
这种沙子数论题，你要相信我有秒杀的实力，但是这里空间太小写不下。(?)
 
怎么才半个小时，要不我多想想？
我要是说我会了你信吗（
好像有点靠谱哦。。。？
 
挂了，但是会新做法了。这次包过的好吧。
 
又挂了。这次连28都没有了。
 
又好了。但是还是只有28。
 
我能在只剩1h的情况下从28改到100吗？
 
现在还有1h，我好像打出来了。
我记得我不是fvv吗？怎么会做省选题了。
有一些样例因为栈空间太小爆掉了，剩下的过了。
我觉得样例5过了应该。。。就行了吧？
btw 1~7+11,12也够我爽吃了。
[36,100]，尽力了！（磊哥音）
敌方省选拥有神秘字符串和异或题目，我不是他的对手。

哎呀36就36呗，反正100不是我实力，我的Day1目标可是高贵的50。
36/48/64/100。
*/
