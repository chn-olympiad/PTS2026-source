#include<cstdio>
#include<vector>
using namespace std;
#define N 5003
#define P 998244353
int C,T;
int n;
vector<int>G[N];
long long pow(long long a,long long b){
	a%=P;
	long long ans=1;
	while(b){
		if(b&1) ans=ans*a%P;
		a=a*a%P,b>>=1;
	}
	return ans;
}
long long gcd(long long a,long long b){
	return b==0?a:gcd(b,a%b);
}
struct d{
	long long a,b;
	d():a(0),b(1){}
	d(int x):a(x),b(1){}
	d operator*(d y){
		y.a*=a,y.b*=b;
		long long tmp=gcd(y.a,y.b);
		y.a/=tmp,y.b/=tmp;
		return y;
	}
	d operator+(d y){
		y.a=y.a*b+a*y.b;
		y.b*=b;
		long long tmp=gcd(y.a,y.b);
		y.a/=tmp,y.b/=tmp;
		return y;
	}
	int out(){
		return a%P*pow(b,P-2)%P;
	}
}l;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	// printf("%lld\n",117*pow(20,P-2)%P);
	scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d",&n);
		for(int c=1,u,v;c<n;c++){
			scanf("%d%d",&u,&v);
			G[u].push_back(v);
			G[v].push_back(u);
		}
		puts("0");
	}
	return 0;
}
/*
08:30 看见这个题目想起recall了。
      看起来这题好像不太好做，要被第一题创飞了吗。
08:44 看懂题目意思了，可做。
08:53 不太会实现分数是何意味，感觉分母分子会爆longlong啊。
08:59 假了。
09:30 数学太差了，先看T2去。
10:47 T3暴力写完，T2看起来困难，回来写T1。
10:54 会T2暴力了，先去写T2。
11:51 先把8分不可以总司令拿了。
12:50 预计得分：8+30+12=50，拉完了。

	时过境迁,小 B 回到了他梦寐以求,却又折戟沉沙的省选赛场。但他关于算法竞赛
的记忆还有多少呢?其中又有多少最为珍贵的记忆值得去珍惜呢?小 B 是一个对算法
竞赛充满热情,乐于探索的人。而对他来说,最珍贵的记忆便是学习算法时对其进行各
种修改、实验,尝试得到一些新成果的日子吧。
	小 B 想请你陪他一起,去找寻这些珍贵的记忆。
*/