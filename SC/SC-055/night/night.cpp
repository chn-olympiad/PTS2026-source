//finished: testcase 1~2, 3
//exp: 12pts

/*
过火

是否对你承诺了太多
还是我原本给的就不够
你始终有千万种理由
我一直都跟随你的感受
让你疯 让你去放纵
以为你 有天会感动
关于流言 我装作无动于衷

直到所有的梦已破碎
才看见你的眼泪和后悔
我是多想再给你机会
多想问你究竟爱谁
既然爱 难分是非
就别逃避 勇敢面对
给了他的心
你是否能够要的回

怎么忍心怪你犯了错
是我给你自由过了火
让你更寂寞
才会陷入感情漩涡

怎么忍心让你受折磨
是我给你自由过了火
如果你想飞
伤痛我背

从没有期望你曾内疚
我一再接受你放肆操守
人在说人在笑无重要
你的美丽如纯情美酒
当你心 无言地出走
当爱的 也唯恐不够
常在替你解释想一些理由

陪着你傻下去磨下去
我根本不知有那个对手
长夜里甜蜜里难预算
喜欢你便静静偷走
只记得 如此伤悲
仍只记得 无可推理
谈论我与你
只盼一丝都不记起

其实我的要求都不多
盼你以我处境想想我
你们很快乐
瞒着去干不要过火

其实我的要求都不多
试试以我处境体恤我
你们累了吗
不想清楚 

其实我的要求都不多
盼你以我处境想想我
你们很快乐
瞒着去干不要过火

其实我的要求都不多
试试以我处境体恤我
你们累了吗
不想清楚 
*/

#include<bits/stdc++.h>
using namespace std;

const int MAXN = 250;

int c, T, n, m;
int a[MAXN], b[MAXN], opr[MAXN], tmp[MAXN << 2];
bool fin;

void dfs(int pos, int len) {
  if (fin) return;
  if (pos > len) {
    for (int i = 1; i <= n; i++) {
      tmp[n + i] = a[i];
    }
    int l = n + 1, r = 2 * n;
    for (int i = 1; i <= len; i++) {
      if (opr[i] == 1) {
        tmp[++r] = tmp[l] ^ tmp[l + 1];
        l += 2;
      }
      if (opr[i] == 2) {
        tmp[--l] = tmp[r] ^ tmp[r - 1];
        r -= 2;
      }
    }
    bool flg = 1;
    for (int i = 1; i <= m; i++) {
      if (tmp[l + i - 1] != b[i]) {
        flg = 0;
        break;
      }
    }
    if (flg) {
      fin = 1;
      cout << "Yes" << endl;
      for (int i = 1; i <= len; i++) {
        cout << opr[i] << ' ';
      }
      cout << endl;
    }
    return;
  }
  opr[pos] = 1;
  dfs(pos + 1, len);
  opr[pos] = 2;
  dfs(pos + 1, len);
  return;
}

signed main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  
  cin >> c >> T;
  
  //testcase 1~2
  if (c == 1 || c == 2) {
    while (T--) {
      cin >> n >> m;
      for (int i = 1; i <= n; i++) {
        cin >> a[i];
      }
      for (int i = 1; i <= m; i++) {
        cin >> b[i];
      }
      int len = n - m;
      fin = 0;
      dfs(1, len);
      if (!fin) {
        cout << "No" << endl;
      }
    }
  }
  
  //testcase 3
  if (c == 3) {
    while (T--) {
      cin >> n >> m;
      for (int i = 1; i <= n; i++) {
        cin >> a[i];
      }
      for (int i = 1; i <= m; i++) {
        cin >> b[i];
      }
      int sum = 0;
      for (int i = 1; i <= n; i++) {
        sum ^= a[i];
      }
      if (sum == b[1]) {
        cout << "Yes" << endl;
        for (int i = 1; i <= n - 1; i++) {
          cout << 1 << ' ';
        }
        cout << endl;
      } else {
        cout << "No" << endl;
      }
    }
  }
  
  //testcase 4~6
  if (c >= 4 && c <= 6) {
    while (T--) {
      cin >> n >> m;
      for (int i = 1; i <= n; i++) {
        cin >> a[i];
      }
      for (int i = 1; i <= m; i++) {
        cin >> b[i];
      }
      for (int i = 1; i <= n; i++) {
        tmp[i] = tmp[i - 1] ^ a[i];
      }
      for (int i = n + 1; i <= 2 * n; i++) {
        tmp[i] = tmp[i - 1] ^ a[i - n];
      }
      if (m == 1) {
        if (tmp[n] == b[1]) {
          cout << "Yes" << endl;
          for (int i = 1; i <= n - 1; i++) {
            cout << 1 << ' ';
          }
          cout << endl;
        } else {
          cout << "No" << endl;
        }
      } else {
        if (tmp[n] != b[1] ^ b[2]) {
          cout << "No" << endl;
        } else {
          cout << "Yes" << endl; 
        }
      }
    }
  }
  
  //default
  if (c >= 7) {
    while (T--) {
      cin >> n >> m;
      int suma = 0, sumb = 0;
      for (int i = 1; i <= n; i++) {
        cin >> a[i];
        suma ^= a[i];
      }
      for (int i = 1; i <= m; i++) {
        cin >> b[i];
        sumb ^= b[i];
      }
      if (suma == sumb) {
        cout << "Yes" << endl;
      } else {
        cout << "No" << endl; 
      }
    }
  }
  
  return 0;
}

/*
直到最近, 我才发现我是一个感情如此脆弱与丰富的人. 
在我上文写下这些后, 
我才又重新审视了自己的情感. 

正如 Day1 T1 所言, 我原来一直不想在这场比赛上写回忆录. 
我所说的原因是我不愿意把最后一战搞得太伤感. 
但不如说, 我是害怕伤感, 我在回避伤感. 

又正如 Day1 T2 所言, 我珍惜友情, 会经常为一些小事或短暂的分别而偷偷流泪. 
从上高一开始, 我就突然表现得 (或者实则一直都很) e, 甚至有很多人说我聒噪, 
我也经常莫名其妙地忽然大笑, 这些似乎已经渐渐变成了一种习惯, 就算是在我没有什么心事时. 

我的内心甚至有时觉得我并不是一个 e 人 (虽然测出来我 80% e), 
比如像 Day1 T2 提到的, 我害怕跟陌生人讲话, 
我在跟人说话时会不知道该怎么开口, 该说些什么. 

我不愿意让其他人看到我内心复杂的一面, 试图表现地简单. 
从我看来, 我表演地很成功, 旁人看我都像一个没有什么情感的傻子.  
细想, 其实这些看起来矛盾的行为只是我内心复杂情感的拙劣的掩饰罢了. 

I cry in the cold and quiet night, 
for my love, for my friends, for my opposite performance and emotion.  
*/