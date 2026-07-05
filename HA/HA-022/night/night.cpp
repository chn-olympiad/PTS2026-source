#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define maxn 1010 
ll a[maxn],b[maxn],n,m,t,c,d[maxn];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(c==3){
			ll cur=0;
			for(int i=1;i<=n;i++) cur^=a[i];
			if(cur==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		if(c==4||c==5||c==6){
			ll cur1=0,cur2=0;
			for(int i=1;i<=n;i++) cur1^=a[i];
			for(int i=1;i<=m;i++) cur2^=b[i];
			if(cur1!=cur2){
				cout<<"No\n";
				continue;
			}
			ll flag=0; 
			for(int i=1;i<=n;i++){
				if(flag) break;
				ll tt=0;
				for(int j=i;j<=n;j++){
					if(flag) break;
					tt^=a[j];
					if(tt==b[1]) flag=1;
				}
			}
			if(flag){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		if(c>=7&&c<=11){
			ll pos=4,cur=0,be=3;
			for(int i=4;i<=n;i++){
				cur^=a[i];
				if(pos>m) continue;
				if(cur==b[pos]&&(i-be-1)%3==0){
					be=i;
					pos++;
					cur=0;
				}
			}
			if(!cur&&pos>m){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<'\n';
			}
			else cout<<"No\n";
		}
		continue;
	}
	return 0;
}
/*
8:30 发现第一题好像是我一点没复习的树链剖分，准备逃逸看23
8:37 发现第二题是我不喜欢的字符串，大概看懂题目了，准备先看看3
8:43 发现第三题构造不太好做，选择回去看看第一题
8:52 第一题好像和真正的剖分没啥关系，貌似能做 
8:59 发现了送的8分喵QwQ
9:07 貌似看懂了，暴力好像能写
9:14 发现问题，样例没推出来
9:23 暴力查找答案把答案枚举了出来，但是答案好奇怪
9:25 突然发现题目理解错了，重链长度不对
9:31 改了之后分母对了，但是分子还是不对？
9:44 仔细想了之后我这样算分子好像不可能是奇数，我题目又理解错了？ 
10:08 发现一点，难不成重链并不是确定的，也是题目中的概率？ 
10:18 喵了个喵的，还真是！ 
10:19 终于推出样例了 
10:27 发现第一题比我想得复杂多了，暴力好像都写不了
10:28 放弃第一题，开始写二三部分分 
11:34 放弃第二题的全零测试点，开始写2，3暴力 
12:17 把第三题做了些分数，好消息，发现了"奇异的 "测试点的性质
12:18 发现第三题的暴力好难做，拿了24分撤离了 
12:40 摩卡串k值确认函数完成 
12:58 第二题15分暴力拿到
12:59 吃了块巧克力，准备开始检查了，顺便写一些游记 
13:13 不想写了，准备回酒店玩gtnh（bushi） 
13:18 第一次提交 

也不知道luogu有没有省选迷惑行为大赏，挺想上的喵
就这样吧喵
可惜了，只学了不到一年半的时间，看来第一次的比赛只能到这了喵

画个画吧喵
                喵        喵 
            喵喵喵喵喵喵喵喵喵喵     喵 
                 喵      喵          喵 
                                     喵 
  喵喵喵喵	   喵喵喵喵喵喵喵        喵 
  喵    喵	   喵    喵    喵        喵 
  喵    喵     喵    喵    喵        喵 
  喵喵喵喵     喵喵喵喵喵喵喵        喵 
         	   喵    喵    喵 
			   喵    喵    喵        喵 
			   喵喵喵喵喵喵喵
			     
 
*/
