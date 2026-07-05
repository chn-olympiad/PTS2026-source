#include<bits/stdc++.h>
using namespace std;
constexpr char _char='-';
inline int read()
{
	int x=0;bool f=0;char c=getchar();
	while(c<'0'||c>'9')f^=(c==_char),c=getchar();
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return f?-x:x;
}
inline void towrite(int x)
{
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
inline void write(int x)
{
	if(x<0)putchar(_char),x=-x;
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
constexpr int N=5002;
int cid,t,n,k,a[N],m,l,r,b[N],maxx,minn;
bool ok;
void get()
{
	int ans=0;
	for(int i=1;i<=m;i=-~i)
	{
		for(int j=i,k=1;j<=m&&k<=n;j=-~j,k=-~k)
		{
			if(a[k]<b[j]||(a[k]==b[j]&&k==n))break;
			ans=-~ans;
			if(a[k]>b[j])
			{
				ans+=m-j;
				break;
			}
		}
	}
	if(ans==k)
	{
		ok=1;
		for(int i=1;i<=m;i=-~i)putchar(b[i]^48);
		putchar('\n');
	}
}
void dfsr(int x,int now)
{
	if(ok)return;
	if(!x)
	{
		get();
		return;
	}
	b[now]=0;
	dfsr(~-x,~-now);
	b[now]=1;
	dfsr(~-x,~-now);
}
void dfsl(int x,int now)
{
	if(ok)return;
	if(!x)
	{
		dfsr(r,m);
		return;
	}
	b[now]=0;
	dfsl(~-x,~-now);
	b[now]=1;
	dfsl(~-x,~-now);
}
void work()
{
	n=read(),k=read(),ok=0,maxx=0,minn=1;
	for(int i=1;i<=n;i=-~i)
	{
		a[i]=getchar()^48;
		while(a[i]!=1&&a[i]!=0)a[i]=getchar()^48;
		maxx=max(maxx,a[i]),minn=min(minn,a[i]);
	}
	if(maxx==0)
	{
		for(int i=1;i<=n;i=-~i)b[i]=a[i];
		int kk=k-n*(n+1)/2+1;
		if(kk<0||n==1)return puts("Impossible"),void();
		int num=n;
		for(m=n+1;kk;m=-~m)
		{
			if(kk>=min(num,n-1))kk-=min(num,n-1),a[m]=0,num=-~num;
			else a[m]=1,num=1;
		}
		m=~-m;
		int mm=0;
		for(int j=n+2;j<=m;j=-~j)if(a[j]==1)
		{
			mm=j-1;
			for(int i=1;i<mm;i=-~i)b[i]=0;
			b[mm]=1,num=1;
			kk=k-n*(n+1)/2+1;
			for(int i=n+1;i<mm;i=-~i)kk-=(n-1);
			for(mm=-~mm;kk>0;mm=-~mm)
			{
				if(kk>=min(num,n-1))kk-=min(num,n-1),b[mm]=0,num=-~num;
				else b[mm]=1,num=1;
			}
			mm--;
			if(mm<m)
			{
				m=mm;
				for(int i=1;i<=m;i=-~i)a[i]=b[i];
				j=n+2;
			}
			else break;
		}
		for(int i=1;i<=m;i=-~i)putchar(a[i]^48);
		putchar('\n');
		return;
	}
	if(cid<=3)
	{
		for(m=n;m<=15;m=-~m)
		{
			for(l=0;l<=m-n;l=-~l)
			{
				r=m-n-l;
				for(int i=l+1,j=1;j<=n;i=-~i,j=-~j)b[i]=a[j];
				dfsl(l,l);
				if(ok)return;
			}
		}
		if(!ok)puts("Impossible");
		return;
	}
	if(minn==1)
	{
		if(n==1)
		{
			for(;;m=-~m)if(m*(m+1)/2>k)
			{
				for(int i=1;i<=m;i=-~i)a[i]=0;
				k=m*(m+1)/2-k;
				for(int i=1;i<=m;i=-~i)if(k>=m-i+1)k-=m-i+1,a[i]=1;
				for(int i=1;i<=m;i=-~i)putchar(a[i]^48);
				putchar('\n');
				return;
			}
		}
		for(int len=n;len<=k*2;len=-~len)for(int l=0;l+n<=len;l=-~l)
		{
			int r=len-n-l;
			if((len+len-l+1)*l/2+n-1+(n-1+r)*(n+r)/2==k)
			{
				for(int i=1;i<=l;i=-~i)putchar('0');
				for(int i=1;i<=n;i=-~i)putchar('1');
				for(int i=1;i<=r;i=-~i)putchar('0');
				return;
			}
		}
		puts("Impossible");
		return;
	}
	puts("Impossible");//不可以，总司令！！！ 
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cid=read(),t=read();
	while(t--)work();
	return 0;
}

/*

【联合省选2025】追忆

recall

我常常追忆过去。 

生命瞬间定格在脑海。我将背后的时间裁剪、折叠、蜷曲，揉捏成天上朵朵白云。 

云朵之间亦有分别：积云厚重，而卷云飘渺。 
生命里震撼的场景掠过我的思绪便一生无法忘怀， 
而更为普通平常的记忆在时间的冲刷下只留下些许残骸。 
追忆宛如入梦，太过清楚则无法愉悦自己的幻想，过分模糊却又坠入虚无。 
只要薄雾间的山水，面纱下的女子，那恰到好处的朦胧，才能满足我对美的苛求。 

追忆总在不经意间将我裹进泛黄的纸页里。 
分别又重聚的朋友，推倒又重建的街道。 
种种线索指引着我从一个具体的时刻出发沿时间的河逆流而上。 
曾经的日子无法重来，我只不过是一个过客。 
但我仍然渴望在每一次追忆之旅前留下空闲时光，在一个场景前驻足，在岁月的朦胧里瞭望过去的自己。 
美好的时光曾流过我的身体，我便心满意足。 

过去已经凝固，我带着回忆向前。 
只是时常疏于保管，回忆也在改变各自的形态。 
这给我的追忆旅途带来些许挑战。 

我该在哪里停留？我问我自己。 

省选好像没有迷惑行为大赏。 

*/
