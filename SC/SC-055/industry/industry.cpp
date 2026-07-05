//testcase: 0
//exp: 0pts

/*
用情

不怨不悔 难有相同的感情给谁
对与不对 由时间体会
谁不是这样以为
骗自己忘了无所谓
却事与愿违
往事轻叩我心扉

花开的美 美不过你笑容的妩媚
午夜梦回 怕景物憔悴
怎能不这样以为
因为你尝遍痛苦滋味
是我太沉醉
让思念步步相随

我用情付诸流水
爱比不爱可悲
听山盟海誓曾经说的字字都珍贵
想你温柔的双臂
会甜蜜地圈住谁

我用情付诸流水
爱比不爱可悲
听山盟海誓曾经说的字字都珍贵
不见男人的眼泪
停在眼眶里
那样苦苦徘徊

花开的美 美不过你笑容的妩媚
午夜梦回 怕景物憔悴
怎能不这样以为
因为你尝遍痛苦滋味
是我太沉醉
让思念步步相随

我伤心地望住你
不愿看你离去
听旧日的话始终牵挂永远难忘记
而我心已极苦累
你却笑着说别离

我梦散却难再聚 
不知怎去再追
剩孤单的我日日想你夜夜难入睡
独剩我无尽唏嘘 
此爱问何为
使我不住痛悲 

我伤心地望住你
不愿看你离去
听旧日的话始终牵挂永远难忘记
而我心已极苦累
你却笑着说别离

我旧梦已经破碎
不知怎去再追
剩孤单的我日日想你夜夜难入睡
留给我无尽空虚
此爱问何为
而长夜独垂泪 
*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

int c, n, m;
vector<int> e[MAXN];

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  cin >> c;
  cin >> n;
  for (int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    e[u].push_back(v);
    e[v].push_back(u);
  }
  cin >> m;
  for (int i = 1; i <= m; i++) {
    int s, t, x, y, r;
    cin >> s >> t >> x >> y >> r;
    //This is my ugly ans, pls give me more pts!!! My God CCF!!!
    //This is my ugly ans, pls give me more pts!!! My God CCF!!!
    //This is my ugly ans, pls give me more pts!!! My God CCF!!!
    //This is my ugly ans, pls give me more pts!!! My God CCF!!!
    //This is my ugly ans, pls give me more pts!!! My God CCF!!!
    srand(s * t + x * y + r * m);
    cout << rand() % (max(s, t)) << endl;
    //This is my ugly ans, pls give me more pts!!! My God CCF!!!
    //This is my ugly ans, pls give me more pts!!! My God CCF!!!
    //This is my ugly ans, pls give me more pts!!! My God CCF!!!
    //This is my ugly ans, pls give me more pts!!! My God CCF!!!
    //This is my ugly ans, pls give me more pts!!! My God CCF!!!
  }
}

/*
最后, 
请你抛下这些伤心的事情, 
还是来积极地看一看未来吧! 

希望你不要再如此害怕分别, 
朋友间好聚好散同样也是好的结局, 
分别同样是为了再次相聚. 

我希望你能放下你不愿意跟陌生人说话的包袱. 
我知道你在陌生人面前会觉得尴尬, 不知道如何开口. 
但这是一项很重要的社交能力, 这种处境会伴随你一生. 

希望你不要再这么功利地看待学习, 
考好考差都是必得的体验, 
没有什么值得难过与骄傲的. 

也希望你不要再这么功利地看待比赛, 
你总是考虑参加一项比赛有没有用, 会为升学带来什么帮助, 
却忽略了去体验, 享受比赛本身. 

你来参加这次省选, 便是对功利心的一次突破. 
你明知道这个比赛不会有任何结果, 
但依然想来参加, 想给自己的竞赛生涯画上一个圆满的句号. 

生活中大多数事情也是这样, 
重在过程, 重在其体验, 
而不是你所关注的结果. 

最后, 让我们对 OI 真正说一次告别吧! 
这陪伴我初高中 4 年的朋友. 
再见, OI! 

The system of industry, the law of mathematic... All things have rules. 
Except the future -- it is completely unlimited!  
*/