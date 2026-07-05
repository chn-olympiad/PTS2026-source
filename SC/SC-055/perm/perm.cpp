//testcase: 1~3, 9~10, 11~12, default
//exp: 100pts

/*
别怕我伤心

好久没有你的信
好久没有人陪我谈心
怀念你那柔情似水的眼睛
是我眼中最美丽的星星
异乡的午夜特别冷清
一个男人和一颗热切的心
不知在远方的你是否能感应

我从来不敢许下任何诺言
是因为我知道我们太年轻
你追求的是一种浪漫感觉 
还是那不必负责任的热情 
心中的话到现在才对你表明
希望你能够因此而清醒
希望远方的我不必为你担心

一颗爱你的心
时时刻刻为你转不停
我的爱也曾经
深深温暖你的心灵
你和他之间
是否已经有了真感情
别隐瞒 对我说
别怕我伤心 

好久没有你的信
好久没有人陪我谈心
怀念你那柔情似水的眼睛
是我眼中最美丽的星星
异乡的午夜特别冷清
一个男人和一颗热切的心
不知在远方的你是否能感应

我从来不敢许下任何诺言
是因为我知道我们太年轻
你追求的是一种浪漫感觉 
还是那不必负责任的热情 
心中的话到现在才对你表明
希望你能够因此而清醒
希望远方的我不必为你担心

一颗爱你的心
时时刻刻为你转不停
我的爱也曾经
深深温暖你的心灵
你和他之间
是否已经有了真感情
别隐瞒 对我说
别怕我伤心 

一颗爱你的心
时时刻刻为你转不停
我的爱也曾经
深深温暖你的心灵
你和他之间
是否已经有了真感情
别隐瞒 对我说
别怕我伤心 
*/

#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int c, T;
int p[15], ans[15], pre[15], suf[15];
bool vis[15], fin;
map<pair<int, int>, int> req;

void init(int tc, int tt) {
  c = tc, T = tt;
  return;
}

void dfs(int pos, int n) {
  if (fin) return;
  if (pos >= n - 1) {
    pre[0] = p[0], suf[n - 1] = p[n - 1];
    for (int i = 1; i < n; i++) {
      pre[i] = min(pre[i - 1], p[i]);
    }
    for (int i = n - 2; i >= 0; i--) {
      suf[i] = min(suf[i + 1], p[i]);
    }
    bool flag = 1;
    for (int l = 0; l <= n - 1; l++) {
      for (int r = l; r <= n - 1; r++) {
        if (l == 0 && r == n - 1) continue;
        if (l == 0) {
          if (suf[r + 1] != req[make_pair(l, r)]) {
            flag = 0;
            break;
          }
        } else if (r == n - 1) {
          if (pre[l - 1] != req[make_pair(l, r)]) {
            flag = 0;
            break;
          }
        } else if (min(pre[l - 1], suf[r + 1]) != req[make_pair(l, r)]) {
          flag = 0;
          break;
        }
      }
    }
    if (flag) {
      fin = 1;
      for (int i = 0; i < n; i++) {
        ans[i] = p[i];
      }
    }
    return;
  }
  for (int i = 0; i < n; i++) {
    if (!vis[i]) {
      vis[i] = 1;
      p[pos] = i;
      dfs(pos + 1, n);
      vis[i] = 0;
    }
  }
  return;
}

vector<int> perm(int n) {
  vector<int> a(n);
  
  //testcase 1~3
  if (c >= 1 && c <= 3) {
    for (int i = 0; i < n; i++) {
      p[i] = vis[i] = 0;
    }
    a[0] = p[0] = query(1, n - 1);
    a[n - 1] = p[n - 1] = query(0, n - 2);
    vis[a[0]] = vis[a[n - 1]] = 1;
    for (int l = 0; l <= n - 1; l++) {
      for (int r = l; r <= n - 1; r++) {
        if (l == 0 && r == n - 1) continue;
        req[make_pair(l, r)] = query(l, r);
      }
    }
    fin = 0;
    dfs(1, n);
    for (int i = 0; i < n; i++) {
      a[i] = ans[i];
    }
    return a;
  }
  
	//testcase 9~10
	if (c == 9 || c == 10) {
	  vector<int> b(n);
	  vector<bool> c(n), d(n);
	  for (int i = 0; i < n - 1; i++) {
	    b[i] = query(0, i);
    }
    a[0] = 0, d[0] = 1, c[0] = 1;
    for (int i = n - 1; i >= 1; i--) {
      if (i == n - 1 || b[i - 1] != b[i]) {
        a[i] = b[i - 1], c[i] = 1, d[a[i]] = 1;
      }
    }
    for (int i = 0, j = 0; i < n; i++) {
      if (!c[i]) {
        while (d[j]) j++;
        a[i] = j;
        j++;
      }
    }
    return a;
  }
  
  //testcase 11~12
  if (c == 11 || c == 12) {
    int mid = 0;
    for (int i = 0; i < n; i++) {
      int t = query(i + 1, n - 1);
      if (i > 0 && t == a[i - 1]) {
        mid = i;
        break;
      }
      a[i] = t;
    }
    for (int i = n - 1; i >= mid; i--) {
      int t = query(0, i - 1);
      a[i] = t;
    }
    return a;
  }
  
  //default
  if (c) {
    vector<int> b(n);
	  vector<bool> c(n), d(n);
	  int mid;
	  for (int i = n - 2; i >= 0; i--) {
	    b[i] = query(0, i);
	    if (b[i] == 0) {
	      mid = i + 1; 
	      break;
      }
    }
    a[mid] = 0, d[0] = 1, c[0] = 1;
    for (int i = n - 1; i > mid; i--) {
      if (i == n - 1 || b[i - 1] != b[i]) {
        a[i] = b[i - 1], c[i] = 1, d[a[i]] = 1;
      }
    }
    for (int i = 1; i <= mid; i++) {
      b[i] = query(i, n - 1);
    }
    for (int i = 0; i < mid; i++) {
      if (i == 0 || b[i + 1] != b[i]) {
        a[i] = b[i + 1], c[i] = 1, d[a[i]] = 1;
      }
    }
    for (int l = mid - 1, r = mid + 1, j = 0; j < n; j++) {
      if (!d[j]) {
        while (l > 0 && c[l]) l--;
        while (r < n - 1 && c[r]) r++;
        if (l >= 0 && !c[l] && b[l] <= j) {
          a[l] = j;
          l--;
        } else if (r < n && !c[r] && b[r] <= j) {
          a[r] = j;
          r++;
        }
      }
    }
    return a;
  }
  
  return a;
}

/*
P.S. 爽了, T1最后半个小时调出来了!!! 
tot_exp: 8 + 30 + 12 + 100 + 0 + 0 = 150 !!!  

没招了, 交互 + 构造 + 一个题目长的让人根本读不懂的不知道什么东西的东西
昨天写下了这么多, 
今天也是时候展望一下未来了. 

正如昨天所说, 这次省选算是我的退役之战, 
但并不代表这我要与程序设计竞赛说再见了, 
我还有许多想去参加的其他比赛, 只是大概率不会在参加 NOI 系列的比赛了. 

我已经报名了 APIO 2026 中国区的比赛. 
按照文件是根据 NOIP 的成绩来选人, 我估计 SC 应该就 40+ 左右的名额, 
不知道我这个 rk55 的蒟蒻能不能选的上. 

我挺想去参加这个 APIO 的比赛的, 
因为不管怎么说, 这好歹是我参加的第一个有国际性质的比赛 (虽然我去的是中国区QwQ), 
顺便连着五一还能去北京玩一趟. 

我还想去参加今年 CCPC 的 SC 省赛. 
去年是在乐山参加的, 跟 yhj 和 lyz (impodog 大佬 %%%) 组队. 
虽然是打星队伍, 但当时还是拿了个奖, 合作做题的方式也挺好玩的. 

今年我们敬爱的 impodog 大佬就退役了, 
我现在在和 yhj 讨论要不要带上低一个年纪的神牟 jqj 一起去, 
要被低年级大佬带飞了 QwQ. 

实际上这完了之后学校那边还有很多事. 
先是什么创新能力大赛, 然后还有一直进行的英才计划...
事情真的好多, 但但愿这些奖都有用吧. 

之后, 反正竞赛这边也快差不多了, 我还要开始抓文化. 
上学期期末考试坠机了, 班排掉到 11 了. 
这学期好好把文化整上去, 多花点时间整数学和生物, 还有提升物理的稳定性. 

最后就是高考, 还是要回到这条路. 
希望我参加的这些竞赛能给我升学带来一些便利吧. 
希望高考不要坠机, 高考加油!  

The whole life is a perm. 
We have to order it correctly, thus we'll succeed. 
*/