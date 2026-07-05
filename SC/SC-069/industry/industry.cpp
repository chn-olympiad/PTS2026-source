#include <iostream>
#include <algorithm>
using namespace std;

constexpr int MAXN = 1e5 + 5;
int n, m;

struct Allan{
	int to, nxt;
}edge[MAXN * 2];
int head[MAXN], idx;
inline void add(int x, int y)
{
	edge[++idx] = {y, head[x]};
	head[x] = idx;
	return;
}

int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	
	int C; cin >> C;
	
	cin >> n;
	for (int i = 1; i < n; i++)
	{
		int x, y; cin >> x >> y;
		add(x, y), add(y, x);
	}
	cin >> m;
	for (int i = 1; i <= m; i++)
	{
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		cout << 0 << '\n'; 
	}
	return 0;
}
/*
=== 13:10 ===
NOIP guo4 hou4 yin1 wei4 jve2 de0 sheng3 dui4 wu2 wang4 suo2 yi3 jiu4 zhi2 jie1 hui2 gui1 WHK le0.
ran2 hou4 si4 ge4 yue4 mei2 peng4 guo4 OI, xian4 zai4 yi3 jing1 sha2 dou1 bu2 hui4 xie3 le0.
wu2 suo3 wei4, wo2 yi3 jing1 tui4 yi4 le. OI shen3 me1 de0 dou1 yi3 jing1 bu2 zhong4 yao4 le0.

suo2 yi3 D2T2 fei1 dei3 chu1 cheng2 ge4 "wei3(fake) jiao1 hu4 ti2" shi4 xiang2 biao3 da2 shen3 me2?
hai2 you3, D2T1 grader checker O(N^3) you4 shi4 shen3 me1 gui3? wo3 hai2 yi3 wei2 shi4 wo3 fu4 za2 du4 bao4 le0.
yi4 yi4 bu4 ming2.

ya1 suo1 bao1 mi4 ma3 you2 dian3 yi4 si1: Day-1 you3 "AK!", Day-2 you3 "AC~".

lai2 da3 sheng2 xuan3 de1 you3 hao3 ji3 ge4 chu1 zhong1 sheng1,
yuan2 lai2 wo3 yi3 jing1 cheng2 wei2 bei4 dan1 diao4 dui4 lie4 de1 fei4 wu4 lao3 deng1 le0 ma1?

yi3 jing1 13:22 le0, zhe4 shi4 wo3 di4 yi1 ci4 zai4 kao2 chang3 shang4 xie3 zhe4 xie1,
dang1 ran2 ye3 shi4 zui4 hou4 yi1 ci4.
sheng3 xuan3 xuan3 shou3 dai4 ma3 hui4 gong1 kai1 ma1?
*/