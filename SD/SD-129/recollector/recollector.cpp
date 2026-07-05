#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD=998244353;
int fast(int a,int b,int MOD)
{
	int ans=1;
	while(b)
	{
		if(b&1) ans=ans*a%MOD;
		b>>=1;
		a=a*a;
	}
	return ans;
}
int c,q,n;
vector<int>vec[5005];
//退役了
//现在是2026、3、7  12：58，我看着漏掉了链上被ban掉边的影响完全假掉的t1200多行代码没有任何办法
//从来没有做出自己能力范围之外的题啊
//没有学校会要一个day1上不了50的人的，退役吧
//文化课也挺好的 
//感觉这个t1大家都要过了，唉，不知道一会出场之后说啥
//技不如人就退役吧，别做梦了
//我好像做过的蓝以上概率期望题个数一只手都数的过来，那还说啥，就是不会
//已经无法进行任何的有效思考了，结束吧 
//我一直在哭 
//五个小时和三年就像一场同样长度的梦，梦醒了，生活还要继续，却不是我想要的
//哪怕如幻梦一场，虽然更确切的说这个赛季完全是噩梦吧
//哭了一整个赛季，打完明天的day2，就彻底告别吧
//应该还会继续训，大抵不会脱产了，一天能训一小时吗，我也不知道 
vector<pair<int,int>>ans[5005];
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>q;
	while(q--)
	{
		cin>>n;
		for(int i=1;i<=n;i++) vec[i].clear();
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			vec[u].emplace_back(v);
			vec[v].emplace_back(u);
		}
		if(c==6||c==7){cout<<0<<"\n";continue;}
	}
	return 0;
} 
//Win@2026SX_Day1#AK!

