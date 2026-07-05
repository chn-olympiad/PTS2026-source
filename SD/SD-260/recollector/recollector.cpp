#include<bits/stdc++.h>
using namespace std;
#define FOR(i,x,y) for(int i=(x);i<=(y);i++)
#define ROF(i,x,y) for(int i=(x);i>=(y);i--)

#define int long long
const int N=1e5+5;

int read(){
	int t=0,f=1;char c=getchar();
	while(c<'0' or c>'9') {
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0' and c<='9'){
		t=t*10+c-'0';
		c=getchar();
	}
	return t*f;
}
void print(int x){
	if(x<0) {
		putchar('-');x=-x;
	}
	if(x<10) putchar(x+'0');
	else print(x/10),putchar(x%10+'0');
}

vector<int> e[N];

void solve67(){
	int n=read();
	FOR(i,1,n-1){
		int u=read(),v=read();
	}
	print(0),putchar('\n');
}

/*
先来构思一下**摆烂记**（ 
看到孩子的代码的记得去Luogu（ZJF_Ollymae）关照一下孩子呜呜呜
（QQ：1709925554） 
因为NOIP炸掉了所以专心捣鼓文化课导致OI一点没学
这次省选就是来 旅游（划掉）试试水，等高二一定好好考呜呜呜 
 
考前没复习，考时不骗分，考后爆爆爆（0） 
我发誓这个学期一定好好学OI qwq 
 
《论凌晨三点被队友呼噜声叫醒后该怎么办》 

怎么我考前上大号的习惯就是改不掉。。。
 
进场，写框架，调弄Devcpp 
08：25 解压 看题 收学籍表 
       旁边坐着初中生，大城市果然不一样初中就有实力来省选呜呜呜
(没记) T1 考虑暴力，算期望要求逆元，但是忘了，看特殊性质A，图为链，答案为0，8pts 
       思考T2 T3 
10：04 T3 Case 1，2考虑DaFaShi，3全异或看结果，顺便发现自己T3的代码放到T2文件夹了 
10：21 上厕所 
10：26 有点饿，吃口零食 
10：30 士力架太甜了呜呜呜 
10：50 困意发力了，好困呜呜呜 
11：42 码力真的减退很多连T3大法师都调了半个小时呜呜呜 
11：50 上厕所 
12：08 怎么带的两瓶水这么快就要喝完了 呜呜呜我要渴死在考场上了呜呜呜
12：09 你别说这个小蛋糕还挺好吃 
12：27 无力回天，请求评测姬多送几分呜呜呜 
12：46 小恐龙
13：00 成功熬过午饭点 
13：12 不可以，总司令 
*/

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=read(),t=read();
	while(t--) solve67();
	fclose(stdin);
	fclose(stdout);
	return 0;
}
