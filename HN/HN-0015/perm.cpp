/*
横浪不思来时浅
天罚九曲复澄晏
落木无心归东水
沉浮更生一渡念
鸢飞鱼跃破江烟
逐橹栖弦问龙殿
船家礼客笑不言
推乱晚照摇星天

天浆酹西洲 昆仑不受
发诸水 千转向三丘
南北分野争流 却使人羡鸟悲兽
望断于河左江右

剡楫而（li）舟 航以解忧
鱼鳖难荡 松栎莫寿
秋风放鹤绕汀洲
垂云寻歌到涧沟
兰舟竟做雁字头

百（ke）自竞逐 渔火极数
（不是哥们为什么百ke争流的ke打不出来啊，还是我记错音了）
漕江一沿漱 三五王都
画舫试辞赋 题出 yu huang 战鼓
思篇亦思渚

执帆扯舵 不羡灵槎飘渺
敢收人间大梦作缆 六功作锚
天水惊起万重涛
怎阻汉家游龙道
且看谁人弄潮 谁人击chao

赴中流 长风万钧扶天工
穿州过县 纵横周通
八千里踏川披虹
不做英雄 且当愚公
*/

#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,N;
void init(int c,int t){C=c;return;}
// int query(int l,int r);
map<pair<int,int>,int> mp;
int find(int l,int r){
	if(!l&&r==N-1) return N;
	if(!mp.count({l,r})) return mp[{l,r}]=query(l,r);
	return mp[{l,r}];
}
int ans[1000005],id[1000005];
set<int> st;
struct node{int id,val;}a[1000005];
int cnta=0;
bool cmp(node x,node y){return x.val<y.val;}
vector<int> perm(int n){
	N=n;
	mp.clear(),st.clear(),cnta=0;
	for(int i=0; i<n; i++) ans[i]=-1,id[i]=0;
	int pos=0;
	for(int i=n-1; i>=0; i--){
		if(find(0,i)) id[i]=find(0,i);
		else{pos=i+1;break;}
	}
	for(int i=0; i<pos; i++) id[i]=find(i,n-1);
	ans[pos]=0,a[++cnta]={pos,0};
	if(pos&&find(pos,n-1)!=find(pos-1,n-1)) ans[pos-1]=find(pos,n-1),a[++cnta]={pos-1,find(pos,n-1)};
	if(pos!=n-1&&find(0,pos)!=find(0,pos+1)) ans[pos+1]=find(0,pos),a[++cnta]={pos+1,find(0,pos)};
	for(int i=pos-1; i>0; i--) if(id[i]!=id[i-1]) ans[i-1]=id[i],a[++cnta]={i-1,id[i]};
	for(int i=pos+1; i+1<n; i++) if(id[i]!=id[i+1]) ans[i+1]=id[i],a[++cnta]={i+1,id[i]};
	sort(a+1,a+cnta+1,cmp);
	a[cnta+1]={0,0};
	int nwl=pos,nwr=pos,nwid=2;
	// for(int i=1; i<=cnta; i++) cout<<a[i].id<<' '<<a[i].val<<'\n';
	// cout<<"addd\n";
	// exit(0);
	for(int i=1; i<n; i++){
		// if(i==1) break;
		if(i==a[nwid].val){
			if(nwr<a[nwid].id){for(int j=nwr+1; j<a[nwid].id; j++) st.insert(j);nwr=a[nwid].id;}
			if(nwl>a[nwid].id){for(int j=nwl-1; j>a[nwid].id; j--) st.insert(j);nwl=a[nwid].id;}
			nwid++;
		}
		else{
			ans[*st.begin()]=i;
			st.erase(st.begin());
		}
	}
	// for(int i=0; i<n; i++) cout<<ans[i]<<' ';
	// cout<<'\n';
	vector<int> v;
	for(int i=0; i<n; i++) v.push_back(ans[i]);
	return v;
}
/*
**** **** **** ****
**** **** ********
***** ***** **** ****
******* *******
**** **** *******
******** ******** ********
**** ***** **** *****
******** ********
*** *****
*** *****
**** **** *****
********* ***
******** ***
******* *******
*********
********** ***** *****
******* *****
*****
上面的东西应该没人能看懂吧（）

来点能看懂的

注意到伞降委内瑞拉到突袭伊朗用了 56 天，我们不得不怀疑美国的国策树是这样的：

        确保能源供应（已完成）
   ||                      || 
   ||                      ||
   ||                      ||
向委内瑞拉施压（35天）       强迫伊朗臣服（70天）

那么为什么只隔了 56 天呢？

这说明委内瑞拉很会玩，卡了 14 天的断无此疏！

欸，不知道该写点啥，Day2 分数是 Day1 的三倍（如果不挂），怎么回事呢？

原来我 D1T1 获得了 0pts 的高分！

你们应该能在省选游记里找到我，UID 400783，想上迷惑行为，毕竟这个我真没上过

upd: 13:20

什么叫在考试还剩10分钟的时候告诉我们延时 10min

歌词启动
*/