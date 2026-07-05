//finished: testcase 1~3, testcase 4~6
//exp: 24pts

/*
太想爱你

慌乱城市中 连风都不自由
热闹的街头 就属我最寂寞
是爱的蛊惑 让我又兴起贪求的念头
有多爱我 够不够久 会不会走

藏在柔顺背后 你忠于自我 
情爱里游走 从不曾见你低头 
我却常犯错 像一个太忙太累太傻的陀螺
转个不休 只放不收 停不了手

太想爱你是我压抑不了的念头
想要全面占领你的喜怒哀愁
你已征服了我 却还不属于我
叫我如何不去猜测你在想什么

太想爱你是我压抑不了的折磨
能否请你不要不要选择闪躲
只想爱你的我 太想爱你的我
难道只能在迷雾中 猜你的轮廓 

藏在柔顺背后 你忠于自我 
情爱里游走 从不曾见你低头 
我却常犯错 像一个太忙太累太傻的陀螺
转个不休 只放不收 停不了手

太想爱你是我压抑不了的念头
想要全面占领你的喜怒哀愁
你已征服了我 却还不属于我
叫我如何不去猜测你在想什么

太想爱你是我压抑不了的折磨
能否请你不要不要选择闪躲
只想爱你的我 太想爱你的我
难道只能在迷雾中 猜你的轮廓 

太想爱你是我压抑不了的念头
想要全面占领你的喜怒哀愁
你已征服了我 却还不属于我
叫我如何不去猜测你在想什么

太想爱你是我压抑不了的折磨
能否请你不要不要选择闪躲
只想爱你的我 太想爱你的我
难道只能在迷雾中 猜你的轮廓 
*/

#include<bits/stdc++.h>
using namespace std;

const int MAXN = 210, INF = 0x3f3f3f3f;

int c, T, n, k, SAM[MAXN];
char tmp[MAXN];
bool s[MAXN], t[MAXN], fin;

void dfs(int pos, int len) {
  if (pos > len) {
    if (fin) return;
    bool zichuan = 0;
    for (int st = 1; st + n - 1 <= len; st++) {
      bool bt = 1;
      for (int i = 1; i <= n; i++) {
        if (t[st + i - 1] != s[i]) bt = 0;
      }
      zichuan |= bt;
    }
    if (!zichuan) return;
    int cnt = 0;
    for (int l = 1; l <= len; l++) {
      for (int r = l; r <= len; r++) {
        int bt = 0;
        for (int i = 1; i <= min(r - l + 1, n); i++) {
          if (t[l + i - 1] > s[i]) {
            bt = -1;
            break;
          }
          if (t[l + i - 1] < s[i]) {
            bt = 1;
            break;
          }
        }
        if (bt == 1) cnt++;
        if (bt == 0) {
          if (n > r - l + 1) cnt++;
        }
      }
    }
    if (cnt == k) {
      fin = 1;
      for (int i = 1; i <= len; i++) {
        cout << t[i];
      }
      cout << endl;
    }
    return;
  }
  t[pos] = 0;
  dfs(pos + 1, len);
  t[pos] = 1;
  dfs(pos + 1, len);
  return;
}

signed main() {
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  cin >> c >> T;
  
  //testcase 1~3
  if (c >= 1 && c <= 3) {
    while (T--) {
      cin >> n >> k;
      scanf("%s", tmp + 1);
      for (int i = 1; i <= n; i++) {
        s[i] = (tmp[i] == '1');
      }
      fin = 0;
      for (int len = n; len <= 15 && !fin; len++) {
        dfs(1, len);
      }
      if (!fin) {
        cout << "Impossible" << endl;
      }
    }
  }
  
  //testcase 4~6
  if (c >= 4 && c <= 6) {
    for (int i = 1; i <= 200; i++) {
      SAM[i] = SAM[i - 1] + i;
    }
    while (T--) {
      cin >> n >> k;
      scanf("%s", tmp + 1);
      for (int i = 1; i <= n; i++) {
        s[i] = (tmp[i] == '1');
      }
      int sin = n * (n + 1) / 2 - 1;
      if (k < sin) {
        cout << "Impossible" << endl;
        continue;
      }
      int lft = k - sin;
      int d = lft / (n - 1), r = lft - lft / (n - 1) * (n - 1);
      int mind = d, minr = r;
      int ans = INF, tans = 0;
      for (int k = 0; r + k * d <= lft; k++) {
        tans = n + d - k;
        int tr = r + (n - 1) * k;
        for (int i = n; i >= 1; i--) {
          while (tr >= SAM[i]) {
            tr -= SAM[i];
            tans += i + 1;
          }
        }
        if (ans > tans) {
          ans = tans;
          mind = d - k;
          minr = r + (n - 1) * k;
        }
      }
      for (int i = 1; i <= n + mind; i++) {
        cout << 0;
      }
      for (int i = n; i >= 1; i--) {
        while (minr >= SAM[i]) {
          minr -= SAM[i];
          cout << 1;
          for (int j = 1; j <= i; j++) {
            cout << 0;
          }
        }
      }
      cout << endl;
    }
  }
  
  return 0;
} 

/*
这突然又让我想到了, 这些年在学习和竞赛道路上, 对我最重要的几位挚友. 
细细算下来, 总共有 6 位, 他们已俨然成为我情感的寄托. 
我不愿再次提及你们的名字, 也不愿你们猜测究竟是谁, 只想静静把这些话写在这里. 

可能是因为我害怕跟陌生人说话, 难以交得朋友, 
(虽说旁人可能觉得我这话是瞎讲, 我平常看起来就是一个 e 得不得了的人, 详见 Day1 T3)
才会对你们如此珍惜. 

上面的三首歌, 加上明天的这三首, 这些是我最近比较爱听的, 都是送给你们的, 
前两首都是情歌, 似乎放在这里不太合适. 
但实则, 深挚的友谊又何尝不能如爱情一般深入心底, 用情极深呢?

第三首也可以牵强附会地理解为离别, 致这之中已经离别的几位. 
他们或许是短暂地离开, 或是长久地分别, 
但这些分别, 都曾让我在深夜中痛哭流涕, 这何尝又不像爱情一般呢?

这些歌也不只能代表友情, 
它们也寄托着我的一生中 
对 OI 的热爱, 与石室的羁绊, 与老师, 同学, 队友, 教练的相遇与离别...

Love and friendship are both like a string, 
hard to make, need to maintain, pull my heart. 
*/